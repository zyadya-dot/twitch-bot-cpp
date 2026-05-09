#include "gui/tabs/MusicTab.h"
#include "modules/music/MusicManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QIcon>
#include <QFont>

MusicTab::MusicTab(QWidget* parent)
    : QWidget(parent)
    , nowPlayingLabel(nullptr)
    , artistLabel(nullptr)
    , durationLabel(nullptr)
    , progressBar(nullptr)
    , playButton(nullptr)
    , pauseButton(nullptr)
    , skipButton(nullptr)
    , volumeSlider(nullptr)
    , queueListWidget(nullptr)
    , addToQueueButton(nullptr)
    , clearQueueButton(nullptr)
    , removeFromQueueButton(nullptr)
    , youtubeUrlInput(nullptr)
    , statusLabel(nullptr) {
    
    setupUI();
    setupStyle();
    setupConnections();
}

MusicTab::~MusicTab() {
}

void MusicTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);
    
    // ===== NOW PLAYING SECTION =====
    QGroupBox* nowPlayingGroup = new QGroupBox("Now Playing", this);
    QVBoxLayout* nowPlayingLayout = new QVBoxLayout(nowPlayingGroup);
    nowPlayingLayout->setSpacing(12);
    
    // Song title
    nowPlayingLabel = new QLabel("No song playing", this);
    QFont titleFont("SF Pro Display", 18, QFont::Bold);
    nowPlayingLabel->setFont(titleFont);
    nowPlayingLayout->addWidget(nowPlayingLabel);
    
    // Artist
    artistLabel = new QLabel("", this);
    QFont artistFont("SF Pro Display", 13);
    artistLabel->setFont(artistFont);
    artistLabel->setStyleSheet("color: #666666;");
    nowPlayingLayout->addWidget(artistLabel);
    
    // Progress bar
    progressBar = new QProgressBar(this);
    progressBar->setRange(0, 100);
    progressBar->setValue(0);
    progressBar->setStyleSheet(R"(
        QProgressBar {
            border: none;
            background-color: #e5e5e7;
            border-radius: 4px;
            height: 4px;
        }
        QProgressBar::chunk {
            background-color: #0071e3;
            border-radius: 4px;
        }
    )");
    nowPlayingLayout->addWidget(progressBar);
    
    // Duration
    durationLabel = new QLabel("0:00 / 0:00", this);
    durationLabel->setStyleSheet("color: #666666; font-size: 12px;");
    nowPlayingLayout->addWidget(durationLabel);
    
    // Control buttons
    QHBoxLayout* controlLayout = new QHBoxLayout();
    controlLayout->setSpacing(12);
    
    playButton = new QPushButton("▶ Play", this);
    playButton->setMinimumWidth(100);
    pauseButton = new QPushButton("⏸ Pause", this);
    pauseButton->setMinimumWidth(100);
    skipButton = new QPushButton("⏭ Skip", this);
    skipButton->setMinimumWidth(100);
    
    controlLayout->addWidget(playButton);
    controlLayout->addWidget(pauseButton);
    controlLayout->addWidget(skipButton);
    controlLayout->addStretch();
    
    nowPlayingLayout->addLayout(controlLayout);
    
    // Volume control
    QHBoxLayout* volumeLayout = new QHBoxLayout();
    QLabel* volumeLabel = new QLabel("Volume:", this);
    volumeSlider = new QSlider(Qt::Horizontal, this);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(70);
    volumeSlider->setMaximumWidth(200);
    volumeLayout->addWidget(volumeLabel);
    volumeLayout->addWidget(volumeSlider);
    volumeLayout->addStretch();
    
    nowPlayingLayout->addLayout(volumeLayout);
    mainLayout->addWidget(nowPlayingGroup);
    
    // ===== QUEUE SECTION =====
    QGroupBox* queueGroup = new QGroupBox("Queue", this);
    QVBoxLayout* queueLayout = new QVBoxLayout(queueGroup);
    queueLayout->setSpacing(12);
    
    // URL input
    QHBoxLayout* urlLayout = new QHBoxLayout();
    QLabel* urlLabel = new QLabel("YouTube URL:", this);
    youtubeUrlInput = new QLineEdit(this);
    youtubeUrlInput->setPlaceholderText("https://www.youtube.com/watch?v=...");
    addToQueueButton = new QPushButton("Add to Queue", this);
    addToQueueButton->setMinimumWidth(120);
    
    urlLayout->addWidget(urlLabel);
    urlLayout->addWidget(youtubeUrlInput);
    urlLayout->addWidget(addToQueueButton);
    
    queueLayout->addLayout(urlLayout);
    
    // Queue list
    queueListWidget = new QListWidget(this);
    queueListWidget->setMinimumHeight(250);
    queueLayout->addWidget(queueListWidget);
    
    // Queue control buttons
    QHBoxLayout* queueControlLayout = new QHBoxLayout();
    removeFromQueueButton = new QPushButton("Remove Selected", this);
    clearQueueButton = new QPushButton("Clear All", this);
    
    queueControlLayout->addWidget(removeFromQueueButton);
    queueControlLayout->addWidget(clearQueueButton);
    queueControlLayout->addStretch();
    
    queueLayout->addLayout(queueControlLayout);
    mainLayout->addWidget(queueGroup);
    
    // ===== STATUS SECTION =====
    statusLabel = new QLabel("Ready", this);
    statusLabel->setStyleSheet("color: #34c759; font-size: 12px;");
    mainLayout->addWidget(statusLabel);
    
    mainLayout->addStretch();
    setLayout(mainLayout);
}

void MusicTab::setupStyle() {
    setStyleSheet(R"(
        MusicTab {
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

void MusicTab::setupConnections() {
    // Connect button signals
    connect(playButton, &QPushButton::clicked, this, [this]() {
        statusLabel->setText("Playing...");
    });
    
    connect(pauseButton, &QPushButton::clicked, this, [this]() {
        statusLabel->setText("Paused");
    });
    
    connect(skipButton, &QPushButton::clicked, this, [this]() {
        statusLabel->setText("Skipping to next track...");
    });
    
    connect(addToQueueButton, &QPushButton::clicked, this, [this]() {
        QString url = youtubeUrlInput->text();
        if (!url.isEmpty()) {
            queueListWidget->addItem(url);
            youtubeUrlInput->clear();
            statusLabel->setText("Added to queue");
        }
    });
    
    connect(removeFromQueueButton, &QPushButton::clicked, this, [this]() {
        delete queueListWidget->takeItem(queueListWidget->currentRow());
        statusLabel->setText("Removed from queue");
    });
    
    connect(clearQueueButton, &QPushButton::clicked, this, [this]() {
        queueListWidget->clear();
        statusLabel->setText("Queue cleared");
    });
}

void MusicTab::updateQueueDisplay() {
    // This will be called when queue changes
}

void MusicTab::updateNowPlayingDisplay() {
    // This will be called when now playing changes
}
