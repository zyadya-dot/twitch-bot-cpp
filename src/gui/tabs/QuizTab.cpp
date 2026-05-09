#include "gui/tabs/QuizTab.h"
#include "modules/quiz/QuizEngine.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFont>

QuizTab::QuizTab(QWidget* parent)
    : QWidget(parent)
    , quizTypeComboBox(nullptr)
    , startQuizButton(nullptr)
    , stopQuizButton(nullptr)
    , quizStatusLabel(nullptr)
    , questionLabel(nullptr)
    , questionNumberLabel(nullptr)
    , answerInput(nullptr)
    , submitAnswerButton(nullptr)
    , skipQuestionButton(nullptr)
    , scoreLabel(nullptr)
    , accuracyBar(nullptr)
    , accuracyLabel(nullptr)
    , quizListWidget(nullptr)
    , loadQuizButton(nullptr)
    , createQuizButton(nullptr)
    , statusLabel(nullptr) {
    
    setupUI();
    setupStyle();
    setupConnections();
}

QuizTab::~QuizTab() {
}

void QuizTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);
    
    // ===== QUIZ CONTROL SECTION =====
    QGroupBox* controlGroup = new QGroupBox("Quiz Control", this);
    QVBoxLayout* controlLayout = new QVBoxLayout(controlGroup);
    controlLayout->setSpacing(12);
    
    QHBoxLayout* controlButtonsLayout = new QHBoxLayout();
    
    QLabel* quizTypeLabel = new QLabel("Quiz Type:", this);
    quizTypeComboBox = new QComboBox(this);
    quizTypeComboBox->addItems({"Trivia", "Multiple Choice", "True/False", "Fill in the Blank"});
    
    startQuizButton = new QPushButton("▶ Start Quiz", this);
    startQuizButton->setMinimumWidth(120);
    stopQuizButton = new QPushButton("⏹ Stop Quiz", this);
    stopQuizButton->setMinimumWidth(120);
    
    quizStatusLabel = new QLabel("● Ready", this);
    quizStatusLabel->setStyleSheet("color: #34c759; font-weight: bold;");
    
    controlButtonsLayout->addWidget(quizTypeLabel);
    controlButtonsLayout->addWidget(quizTypeComboBox);
    controlButtonsLayout->addWidget(startQuizButton);
    controlButtonsLayout->addWidget(stopQuizButton);
    controlButtonsLayout->addStretch();
    controlButtonsLayout->addWidget(quizStatusLabel);
    
    controlLayout->addLayout(controlButtonsLayout);
    mainLayout->addWidget(controlGroup);
    
    // ===== QUESTION DISPLAY SECTION =====
    QGroupBox* questionGroup = new QGroupBox("Current Question", this);
    QVBoxLayout* questionLayout = new QVBoxLayout(questionGroup);
    questionLayout->setSpacing(12);
    
    // Question number
    questionNumberLabel = new QLabel("Question 0/0", this);
    questionNumberLabel->setStyleSheet("color: #666666; font-size: 12px;");
    questionLayout->addWidget(questionNumberLabel);
    
    // Question text
    questionLabel = new QLabel("No question loaded", this);
    QFont questionFont("SF Pro Display", 16, QFont::Bold);
    questionLabel->setFont(questionFont);
    questionLabel->setWordWrap(true);
    questionLabel->setMinimumHeight(60);
    questionLayout->addWidget(questionLabel);
    
    // Answer input
    QHBoxLayout* answerLayout = new QHBoxLayout();
    QLabel* answerLabel = new QLabel("Your Answer:", this);
    answerInput = new QLineEdit(this);
    answerInput->setPlaceholderText("Enter your answer...");
    answerInput->setMinimumHeight(36);
    
    submitAnswerButton = new QPushButton("✓ Submit", this);
    submitAnswerButton->setMinimumWidth(100);
    submitAnswerButton->setStyleSheet(R"(
        QPushButton {
            background-color: #34c759;
        }
        QPushButton:hover {
            background-color: #32d74b;
        }
    )");
    
    skipQuestionButton = new QPushButton("⊘ Skip", this);
    skipQuestionButton->setMinimumWidth(100);
    skipQuestionButton->setStyleSheet(R"(
        QPushButton {
            background-color: #a1a1a3;
        }
        QPushButton:hover {
            background-color: #b0b0b3;
        }
    )");
    
    answerLayout->addWidget(answerLabel);
    answerLayout->addWidget(answerInput);
    answerLayout->addWidget(submitAnswerButton);
    answerLayout->addWidget(skipQuestionButton);
    
    questionLayout->addLayout(answerLayout);
    mainLayout->addWidget(questionGroup);
    
    // ===== SCORE SECTION =====
    QGroupBox* scoreGroup = new QGroupBox("Score", this);
    QVBoxLayout* scoreLayout = new QVBoxLayout(scoreGroup);
    scoreLayout->setSpacing(12);
    
    scoreLabel = new QLabel("Score: 0/0", this);
    QFont scoreFont("SF Pro Display", 14, QFont::Bold);
    scoreLabel->setFont(scoreFont);
    scoreLayout->addWidget(scoreLabel);
    
    accuracyBar = new QProgressBar(this);
    accuracyBar->setRange(0, 100);
    accuracyBar->setValue(0);
    accuracyBar->setStyleSheet(R"(
        QProgressBar {
            border: none;
            background-color: #e5e5e7;
            border-radius: 6px;
            height: 20px;
        }
        QProgressBar::chunk {
            background-color: #34c759;
            border-radius: 6px;
        }
    )");
    scoreLayout->addWidget(accuracyBar);
    
    accuracyLabel = new QLabel("Accuracy: 0%", this);
    accuracyLabel->setStyleSheet("color: #666666; font-size: 12px;");
    scoreLayout->addWidget(accuracyLabel);
    
    mainLayout->addWidget(scoreGroup);
    
    // ===== QUIZ LIBRARY SECTION =====
    QGroupBox* libraryGroup = new QGroupBox("Quiz Library", this);
    QVBoxLayout* libraryLayout = new QVBoxLayout(libraryGroup);
    libraryLayout->setSpacing(12);
    
    quizListWidget = new QListWidget(this);
    quizListWidget->setMinimumHeight(150);
    quizListWidget->addItem("Sample Quiz 1");
    quizListWidget->addItem("Sample Quiz 2");
    quizListWidget->addItem("Sample Quiz 3");
    libraryLayout->addWidget(quizListWidget);
    
    QHBoxLayout* libraryButtonsLayout = new QHBoxLayout();
    loadQuizButton = new QPushButton("📂 Load Quiz", this);
    createQuizButton = new QPushButton("➕ Create Quiz", this);
    
    libraryButtonsLayout->addWidget(loadQuizButton);
    libraryButtonsLayout->addWidget(createQuizButton);
    libraryButtonsLayout->addStretch();
    
    libraryLayout->addLayout(libraryButtonsLayout);
    mainLayout->addWidget(libraryGroup);
    
    // ===== STATUS SECTION =====
    statusLabel = new QLabel("Ready", this);
    statusLabel->setStyleSheet("color: #333333; font-size: 12px;");
    mainLayout->addWidget(statusLabel);
    
    mainLayout->addStretch();
    setLayout(mainLayout);
}

void QuizTab::setupStyle() {
    setStyleSheet(R"(
        QuizTab {
            background-color: #f5f5f7;
        }
        QGroupBox {
            background-color: #ffffff;
            border: 1px solid #d5d5d7;
            border-radius: 8px;
            margin-top: 10px;
            padding-top: 10px;
            font-weight: 500;
            color: #333333;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 3px 0 3px;
        }
    )");
}

void QuizTab::setupConnections() {
    connect(startQuizButton, &QPushButton::clicked, this, [this]() {
        quizStatusLabel->setText("● Running");
        quizStatusLabel->setStyleSheet("color: #34c759; font-weight: bold;");
        statusLabel->setText("Quiz started");
        answerInput->setFocus();
    });
    
    connect(stopQuizButton, &QPushButton::clicked, this, [this]() {
        quizStatusLabel->setText("● Ready");
        quizStatusLabel->setStyleSheet("color: #34c759; font-weight: bold;");
        statusLabel->setText("Quiz stopped");
    });
    
    connect(submitAnswerButton, &QPushButton::clicked, this, [this]() {
        QString answer = answerInput->text();
        if (!answer.isEmpty()) {
            statusLabel->setText("Answer submitted");
            answerInput->clear();
            answerInput->setFocus();
        }
    });
    
    connect(answerInput, &QLineEdit::returnPressed, submitAnswerButton, &QPushButton::click);
    
    connect(skipQuestionButton, &QPushButton::clicked, this, [this]() {
        statusLabel->setText("Question skipped");
        answerInput->clear();
        answerInput->setFocus();
    });
    
    connect(loadQuizButton, &QPushButton::clicked, this, [this]() {
        int currentRow = quizListWidget->currentRow();
        if (currentRow >= 0) {
            QString quizName = quizListWidget->item(currentRow)->text();
            statusLabel->setText("Loaded: " + quizName);
        }
    });
    
    connect(createQuizButton, &QPushButton::clicked, this, [this]() {
        statusLabel->setText("Create quiz dialog would open here");
    });
}

void QuizTab::updateQuestionDisplay() {
    // This will be called when question updates
}

void QuizTab::updateScoreDisplay() {
    // This will be called when score updates
}
