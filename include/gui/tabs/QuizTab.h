#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <QLineEdit>
#include <QProgressBar>
#include <QComboBox>
#include <memory>

class QuizEngine;

class QuizTab : public QWidget {
    Q_OBJECT

public:
    QuizTab(QWidget* parent = nullptr);
    ~QuizTab();

private:
    void setupUI();
    void setupStyle();
    void setupConnections();
    void updateQuestionDisplay();
    void updateScoreDisplay();

    // UI Components
    // Quiz control
    QComboBox* quizTypeComboBox;
    QPushButton* startQuizButton;
    QPushButton* stopQuizButton;
    QLabel* quizStatusLabel;

    // Question display
    QLabel* questionLabel;
    QLabel* questionNumberLabel;
    QLineEdit* answerInput;
    QPushButton* submitAnswerButton;
    QPushButton* skipQuestionButton;

    // Score display
    QLabel* scoreLabel;
    QProgressBar* accuracyBar;
    QLabel* accuracyLabel;

    // Quiz list
    QListWidget* quizListWidget;
    QPushButton* loadQuizButton;
    QPushButton* createQuizButton;

    // Status
    QLabel* statusLabel;

    // Backend
    std::unique_ptr<QuizEngine> quizEngine;
};
