#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <memory>

class ChatManager;

class ChatTab : public QWidget {
    Q_OBJECT

public:
    ChatTab(QWidget* parent = nullptr);
    ~ChatTab();

private:
    void setupUI();
    void setupStyle();
    void setupConnections();
    void updateChatDisplay();
    void addChatMessage(const QString& username, const QString& message, bool isBot);

    // UI Components
    // Chat display
    QListWidget* chatListWidget;
    QLineEdit* messageInput;
    QPushButton* sendButton;

    // Moderation
    QPushButton* banButton;
    QPushButton* timeoutButton;
    QPushButton* modButton;
    QPushButton* unmodButton;
    QLineEdit* usernameInput;

    // Status
    QLabel* statusLabel;
    QLabel* connectionStatusLabel;

    // Backend
    std::unique_ptr<ChatManager> chatManager;
};
