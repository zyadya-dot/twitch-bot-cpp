#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QListWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <memory>

class TTSManager;

class TTSTab : public QWidget {
    Q_OBJECT

public:
    TTSTab(QWidget* parent = nullptr);
    ~TTSTab();

private:
    void setupUI();
    void setupStyle();
    void setupConnections();
    void updateVoiceList();
    void updateBlacklistDisplay();

    // UI Components
    // Server control
    QPushButton* startServerButton;
    QPushButton* stopServerButton;
    QLabel* serverStatusLabel;

    // Voice settings
    QComboBox* voiceComboBox;
    QSpinBox* pitchSpinBox;
    QSpinBox* rateSpinBox;
    QPushButton* testVoiceButton;

    // User voice assignment
    QLineEdit* usernameInput;
    QComboBox* userVoiceComboBox;
    QPushButton* assignVoiceButton;
    QListWidget* assignmentListWidget;

    // Blacklist
    QListWidget* blacklistWidget;
    QLineEdit* blacklistVoiceInput;
    QPushButton* addToBlacklistButton;
    QPushButton* removeFromBlacklistButton;

    // Status
    QLabel* statusLabel;

    // Backend
    std::unique_ptr<TTSManager> ttsManager;
};
