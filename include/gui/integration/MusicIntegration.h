#pragma once

#include <QObject>
#include <QTimer>
#include <memory>

class MusicTab;
class MusicManager;

class MusicIntegration : public QObject {
    Q_OBJECT

public:
    MusicIntegration(MusicTab* tab, MusicManager* manager);
    ~MusicIntegration();

private slots:
    void onPlayClicked();
    void onPauseClicked();
    void onSkipClicked();
    void onAddToQueueClicked();
    void onRemoveFromQueueClicked();
    void onClearQueueClicked();
    void onVolumeChanged(int volume);
    void updateProgress();
    void updateQueueDisplay();
    void updateNowPlayingDisplay();

signals:
    void queueUpdated();
    void nowPlayingUpdated();

private:
    void setupConnections();
    void startProgressTracking();

    MusicTab* tab;
    MusicManager* manager;
    QTimer* updateTimer;
};
