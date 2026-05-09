#include "gui/tabs/TTSTab.h"
#include "modules/tts/TTSManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFont>

TTSTab::TTSTab(QWidget* parent)
    : QWidget(parent)
    , startServerButton(nullptr)
    , stopServerButton(nullptr)
    , serverStatusLabel(nullptr)
    , voiceComboBox(nullptr)
    , pitchSpinBox(nullptr)
    , rateSpinBox(nullptr)
    , testVoiceButton(nullptr)
    , usernameInput(nullptr)
    , userVoiceComboBox(nullptr)
    , assignVoiceButton(nullptr)
    , assignmentListWidget(nullptr)
    , blacklistWidget(nullptr)
    , blacklistVoiceInput(nullptr)
    , addToBlacklistButton(nullptr)
    , removeFromBlacklistButton(nullptr)
    , statusLabel(nullptr) {
    
    setupUI();
    setupStyle();
    setupConnections();
}

TTSTab::~TTSTab() {
}

void TTSTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);
    
    // ===== SERVER CONTROL SECTION =====
    QGroupBox* serverGroup = new QGroupBox("Server Control", this);
    QVBoxLayout* serverLayout = new QVBoxLayout(serverGroup);
    serverLayout->setSpacing(12);
    
    QHBoxLayout* serverControlLayout = new QHBoxLayout();
    startServerButton = new QPushButton("▶ Start Server", this);
    stopServerButton = new QPushButton("⏹ Stop Server", this);
    serverStatusLabel = new QLabel("● Stopped", this);
    serverStatusLabel->setStyleSheet("color: #ff3b30; font-weight: bold;");
    
    serverControlLayout->addWidget(startServerButton);
    serverControlLayout->addWidget(stopServerButton);
    serverControlLayout->addStretch();
    serverControlLayout->addWidget(serverStatusLabel);
    
    serverLayout->addLayout(serverControlLayout);
    mainLayout->addWidget(serverGroup);
    
    // ===== VOICE SETTINGS SECTION =====
    QGroupBox* voiceSettingsGroup = new QGroupBox("Voice Settings", this);
    QVBoxLayout* voiceSettingsLayout = new QVBoxLayout(voiceSettingsGroup);
    voiceSettingsLayout->setSpacing(12);
    
    // Voice selection
    QHBoxLayout* voiceLayout = new QHBoxLayout();
    QLabel* voiceLabel = new QLabel("Voice:", this);
    voiceComboBox = new QComboBox(this);
    voiceComboBox->addItems({"Voice 1", "Voice 2", "Voice 3", "Voice 4"});
    voiceLayout->addWidget(voiceLabel);
    voiceLayout->addWidget(voiceComboBox);
    voiceLayout->addStretch();
    voiceSettingsLayout->addLayout(voiceLayout);
    
    // Pitch and rate
    QHBoxLayout* pitchRateLayout = new QHBoxLayout();
    
    QLabel* pitchLabel = new QLabel("Pitch:", this);
    pitchSpinBox = new QSpinBox(this);
    pitchSpinBox->setRange(50, 150);
    pitchSpinBox->setValue(100);
    pitchSpinBox->setSuffix("%");
    
    QLabel* rateLabel = new QLabel("Rate:", this);
    rateSpinBox = new QSpinBox(this);
    rateSpinBox->setRange(50, 150);
    rateSpinBox->setValue(100);
    rateSpinBox->setSuffix("%");
    
    testVoiceButton = new QPushButton("🔊 Test Voice", this);
    
    pitchRateLayout->addWidget(pitchLabel);
    pitchRateLayout->addWidget(pitchSpinBox);
    pitchRateLayout->addWidget(rateLabel);
    pitchRateLayout->addWidget(rateSpinBox);
    pitchRateLayout->addStretch();
    pitchRateLayout->addWidget(testVoiceButton);
    
    voiceSettingsLayout->addLayout(pitchRateLayout);
    mainLayout->addWidget(voiceSettingsGroup);
    
    // ===== USER VOICE ASSIGNMENT SECTION =====
    QGroupBox* assignmentGroup = new QGroupBox("User Voice Assignment", this);
    QVBoxLayout* assignmentLayout = new QVBoxLayout(assignmentGroup);
    assignmentLayout->setSpacing(12);
    
    // Input fields
    QHBoxLayout* assignInputLayout = new QHBoxLayout();
    QLabel* usernameLabel = new QLabel("Username:", this);
    usernameInput = new QLineEdit(this);
    usernameInput->setPlaceholderText("Enter username");
    usernameInput->setMinimumHeight(32);
    
    QLabel* assignVoiceLabel = new QLabel("Voice:", this);
    userVoiceComboBox = new QComboBox(this);
    userVoiceComboBox->addItems({"Voice 1", "Voice 2", "Voice 3", "Voice 4"});
    
    assignVoiceButton = new QPushButton("Assign", this);
    assignVoiceButton->setMinimumWidth(100);
    
    assignInputLayout->addWidget(usernameLabel);
    assignInputLayout->addWidget(usernameInput);
    assignInputLayout->addWidget(assignVoiceLabel);
    assignInputLayout->addWidget(userVoiceComboBox);
    assignInputLayout->addWidget(assignVoiceButton);
    
    assignmentLayout->addLayout(assignInputLayout);
    
    // Assignment list
    assignmentListWidget = new QListWidget(this);
    assignmentListWidget->setMinimumHeight(150);
    assignmentLayout->addWidget(assignmentListWidget);
    
    mainLayout->addWidget(assignmentGroup);
    
    // ===== BLACKLIST SECTION =====
    QGroupBox* blacklistGroup = new QGroupBox("Voice Blacklist", this);
    QVBoxLayout* blacklistLayout = new QVBoxLayout(blacklistGroup);
    blacklistLayout->setSpacing(12);
    
    // Blacklist input
    QHBoxLayout* blacklistInputLayout = new QHBoxLayout();
    blacklistVoiceInput = new QLineEdit(this);
    blacklistVoiceInput->setPlaceholderText("Enter voice to blacklist");
    blacklistVoiceInput->setMinimumHeight(32);
    
    addToBlacklistButton = new QPushButton("+ Add", this);
    addToBlacklistButton->setMinimumWidth(100);
    removeFromBlacklistButton = new QPushButton("- Remove", this);
    removeFromBlacklistButton->setMinimumWidth(100);
    
    blacklistInputLayout->addWidget(blacklistVoiceInput);
    blacklistInputLayout->addWidget(addToBlacklistButton);
    blacklistInputLayout->addWidget(removeFromBlacklistButton);
    
    blacklistLayout->addLayout(blacklistInputLayout);
    
    // Blacklist display
    blacklistWidget = new QListWidget(this);
    blacklistWidget->setMinimumHeight(150);
    blacklistLayout->addWidget(blacklistWidget);
    
    mainLayout->addWidget(blacklistGroup);
    
    // ===== STATUS SECTION =====
    statusLabel = new QLabel("Ready", this);
    statusLabel->setStyleSheet("color: #333333; font-size: 12px;");
    mainLayout->addWidget(statusLabel);
    
    mainLayout->addStretch();
    setLayout(mainLayout);
}

void TTSTab::setupStyle() {
    setStyleSheet(R"(
        TTSTab {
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

void TTSTab::setupConnections() {
    connect(startServerButton, &QPushButton::clicked, this, [this]() {
        serverStatusLabel->setText("● Running");
        serverStatusLabel->setStyleSheet("color: #34c759; font-weight: bold;");
        statusLabel->setText("Server started");
    });
    
    connect(stopServerButton, &QPushButton::clicked, this, [this]() {
        serverStatusLabel->setText("● Stopped");
        serverStatusLabel->setStyleSheet("color: #ff3b30; font-weight: bold;");
        statusLabel->setText("Server stopped");
    });
    
    connect(testVoiceButton, &QPushButton::clicked, this, [this]() {
        statusLabel->setText("Testing voice...");
    });
    
    connect(assignVoiceButton, &QPushButton::clicked, this, [this]() {
        QString username = usernameInput->text();
        QString voice = userVoiceComboBox->currentText();
        if (!username.isEmpty()) {
            assignmentListWidget->addItem(username + " → " + voice);
            usernameInput->clear();
            statusLabel->setText("Voice assigned to " + username);
        }
    });
    
    connect(addToBlacklistButton, &QPushButton::clicked, this, [this]() {
        QString voice = blacklistVoiceInput->text();
        if (!voice.isEmpty()) {
            blacklistWidget->addItem(voice);
            blacklistVoiceInput->clear();
            statusLabel->setText("Voice added to blacklist");
        }
    });
    
    connect(removeFromBlacklistButton, &QPushButton::clicked, this, [this]() {
        delete blacklistWidget->takeItem(blacklistWidget->currentRow());
        statusLabel->setText("Voice removed from blacklist");
    });
}

void TTSTab::updateVoiceList() {
    // This will be called when voice list updates
}

void TTSTab::updateBlacklistDisplay() {
    // This will be called when blacklist updates
}
