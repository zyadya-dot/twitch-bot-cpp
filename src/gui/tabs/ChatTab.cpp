#include "gui/tabs/ChatTab.h"
#include "modules/chat/ChatManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFont>

ChatTab::ChatTab(QWidget* parent)
    : QWidget(parent)
    , chatListWidget(nullptr)
    , messageInput(nullptr)
    , sendButton(nullptr)
    , banButton(nullptr)
    , timeoutButton(nullptr)
    , modButton(nullptr)
    , unmodButton(nullptr)
    , usernameInput(nullptr)
    , statusLabel(nullptr)
    , connectionStatusLabel(nullptr) {
    
    setupUI();
    setupStyle();
    setupConnections();
}

ChatTab::~ChatTab() {
}

void ChatTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);
    
    // ===== CHAT DISPLAY SECTION =====
    QGroupBox* chatGroup = new QGroupBox("Chat Messages", this);
    QVBoxLayout* chatLayout = new QVBoxLayout(chatGroup);
    chatLayout->setSpacing(12);
    
    // Chat list
    chatListWidget = new QListWidget(this);
    chatListWidget->setMinimumHeight(300);
    chatListWidget->setStyleSheet(R"(
        QListWidget {
            background-color: #ffffff;
            border: 1px solid #d5d5d7;
            border-radius: 6px;
        }
        QListWidget::item {
            padding: 8px;
            border-bottom: 1px solid #f5f5f7;
        }
        QListWidget::item:selected {
            background-color: #e8f4ff;
        }
    )");
    chatLayout->addWidget(chatListWidget);
    
    // Message input
    QHBoxLayout* inputLayout = new QHBoxLayout();
    messageInput = new QLineEdit(this);
    messageInput->setPlaceholderText("Type a message...");
    messageInput->setMinimumHeight(36);
    sendButton = new QPushButton("Send", this);
    sendButton->setMinimumWidth(80);
    
    inputLayout->addWidget(messageInput);
    inputLayout->addWidget(sendButton);
    chatLayout->addLayout(inputLayout);
    
    mainLayout->addWidget(chatGroup);
    
    // ===== MODERATION SECTION =====
    QGroupBox* moderationGroup = new QGroupBox("Moderation", this);
    QVBoxLayout* modLayout = new QVBoxLayout(moderationGroup);
    modLayout->setSpacing(12);
    
    // Username input
    QHBoxLayout* usernameLayout = new QHBoxLayout();
    QLabel* usernameLabel = new QLabel("Username:", this);
    usernameInput = new QLineEdit(this);
    usernameInput->setPlaceholderText("Enter username");
    usernameInput->setMinimumHeight(32);
    usernameLayout->addWidget(usernameLabel);
    usernameLayout->addWidget(usernameInput);
    modLayout->addLayout(usernameLayout);
    
    // Moderation buttons
    QHBoxLayout* modButtonsLayout = new QHBoxLayout();
    modButtonsLayout->setSpacing(8);
    
    banButton = new QPushButton("🚫 Ban", this);
    banButton->setMinimumWidth(100);
    banButton->setStyleSheet(R"(
        QPushButton {
            background-color: #ff3b30;
        }
        QPushButton:hover {
            background-color: #ff453a;
        }
    )");
    
    timeoutButton = new QPushButton("⏱ Timeout", this);
    timeoutButton->setMinimumWidth(100);
    timeoutButton->setStyleSheet(R"(
        QPushButton {
            background-color: #ff9500;
        }
        QPushButton:hover {
            background-color: #ff9500;
        }
    )");
    
    modButton = new QPushButton("⭐ Mod", this);
    modButton->setMinimumWidth(100);
    modButton->setStyleSheet(R"(
        QPushButton {
            background-color: #34c759;
        }
        QPushButton:hover {
            background-color: #32d74b;
        }
    )");
    
    unmodButton = new QPushButton("✖ Unmod", this);
    unmodButton->setMinimumWidth(100);
    
    modButtonsLayout->addWidget(banButton);
    modButtonsLayout->addWidget(timeoutButton);
    modButtonsLayout->addWidget(modButton);
    modButtonsLayout->addWidget(unmodButton);
    modButtonsLayout->addStretch();
    
    modLayout->addLayout(modButtonsLayout);
    mainLayout->addWidget(moderationGroup);
    
    // ===== STATUS SECTION =====
    QHBoxLayout* statusLayout = new QHBoxLayout();
    statusLabel = new QLabel("Ready", this);
    statusLabel->setStyleSheet("color: #333333; font-size: 12px;");
    connectionStatusLabel = new QLabel("● Connected", this);
    connectionStatusLabel->setStyleSheet("color: #34c759; font-size: 12px;");
    
    statusLayout->addWidget(statusLabel);
    statusLayout->addStretch();
    statusLayout->addWidget(connectionStatusLabel);
    mainLayout->addLayout(statusLayout);
    
    mainLayout->addStretch();
    setLayout(mainLayout);
}

void ChatTab::setupStyle() {
    setStyleSheet(R"(
        ChatTab {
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

void ChatTab::setupConnections() {
    connect(sendButton, &QPushButton::clicked, this, [this]() {
        QString message = messageInput->text();
        if (!message.isEmpty()) {
            addChatMessage("You", message, true);
            messageInput->clear();
            statusLabel->setText("Message sent");
        }
    });
    
    connect(messageInput, &QLineEdit::returnPressed, sendButton, &QPushButton::click);
    
    connect(banButton, &QPushButton::clicked, this, [this]() {
        QString username = usernameInput->text();
        if (!username.isEmpty()) {
            statusLabel->setText("Banned: " + username);
            usernameInput->clear();
        }
    });
    
    connect(timeoutButton, &QPushButton::clicked, this, [this]() {
        QString username = usernameInput->text();
        if (!username.isEmpty()) {
            statusLabel->setText("Timed out: " + username);
            usernameInput->clear();
        }
    });
    
    connect(modButton, &QPushButton::clicked, this, [this]() {
        QString username = usernameInput->text();
        if (!username.isEmpty()) {
            statusLabel->setText("Modded: " + username);
            usernameInput->clear();
        }
    });
    
    connect(unmodButton, &QPushButton::clicked, this, [this]() {
        QString username = usernameInput->text();
        if (!username.isEmpty()) {
            statusLabel->setText("Unmodded: " + username);
            usernameInput->clear();
        }
    });
}

void ChatTab::updateChatDisplay() {
    // This will be called when chat updates
}

void ChatTab::addChatMessage(const QString& username, const QString& message, bool isBot) {
    QString displayText = QString("[%1] %2: %3").arg(isBot ? "BOT" : "USER", username, message);
    chatListWidget->addItem(displayText);
    chatListWidget->scrollToBottom();
}
