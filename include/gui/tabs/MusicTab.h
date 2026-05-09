#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QListWidget>
#include <QLineEdit>
#include <QProgressBar>
#include <memory>

class MusicManager;

class MusicTab : public QWidget {
    Q_OBJECT

public:
    MusicTab(QWidget* parent = nullptr);
    ~MusicTab();
    
    // Getters for integration
    QPushButton* getPlayButton() const { return playButton; }
    QPushButton* getPauseButton() const { return pauseButton; }
    QPushButton* getSkipButton() const { return skipButton; }
    QPushButton* getAddButton() const { return addToQueueButton; }
    QPushButton* getRemoveButton() const { return removeFromQueueButton; }
    QPushButton* getClearButton() const { return clearQueueButton; }
    QSlider* getVolumeSlider() const { return volumeSlider; }
    QLineEdit* getUrlInput() const { return youtubeUrlInput; }
    QListWidget* getQueueListWidget() const { return queueListWidget; }
    QLabel* getNowPlayingLabel() const { return nowPlayingLabel; }
    QLabel* getArtistLabel() const { return artistLabel; }
    QLabel* getDurationLabel() const { return durationLabel; }
    QProgressBar* getProgressBar() const { return progressBar; }
    QLabel* getStatusLabel() const { return statusLabel; }

private:
    void setupUI();
    void setupStyle();
    void setupConnections();
    void updateQueueDisplay();
    void updateNowPlayingDisplay();

    // UI Components
    // Now Playing Section
    QLabel* nowPlayingLabel;
    QLabel* artistLabel;
    QLabel* durationLabel;
    QProgressBar* progressBar;
    QPushButton* playButton;
    QPushButton* pauseButton;
    QPushButton* skipButton;
    QSlider* volumeSlider;

    // Queue Section
    QListWidget* queueListWidget;
    QPushButton* addToQueueButton;
    QPushButton* clearQueueButton;
    QPushButton* removeFromQueueButton;
    QLineEdit* youtubeUrlInput;

    // Status
    QLabel* statusLabel;

    // Backend
    std::unique_ptr<MusicManager> musicManager;
};
