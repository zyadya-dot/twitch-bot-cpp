#include "gui/integration/MusicIntegration.h"
#include "gui/tabs/MusicTab.h"
#include "modules/music/MusicManager.h"
#include "utils/Logger.h"

MusicIntegration::MusicIntegration(MusicTab* tab, MusicManager* manager)
    : tab(tab), manager(manager), updateTimer(nullptr) {
    
    if (!tab || !manager) {
        Logger::error("MusicIntegration: Invalid tab or manager pointer");
        return;
    }
    
    setupConnections();
    startProgressTracking();
}

MusicIntegration::~MusicIntegration() {
    if (updateTimer) {
        updateTimer->stop();
        delete updateTimer;
    }
}

void MusicIntegration::setupConnections() {
    // Connect UI signals to manager slots
    connect(tab->getPlayButton(), &QPushButton::clicked, this, &MusicIntegration::onPlayClicked);
    connect(tab->getPauseButton(), &QPushButton::clicked, this, &MusicIntegration::onPauseClicked);
    connect(tab->getSkipButton(), &QPushButton::clicked, this, &MusicIntegration::onSkipClicked);
    connect(tab->getAddButton(), &QPushButton::clicked, this, &MusicIntegration::onAddToQueueClicked);
    connect(tab->getRemoveButton(), &QPushButton::clicked, this, &MusicIntegration::onRemoveFromQueueClicked);
    connect(tab->getClearButton(), &QPushButton::clicked, this, &MusicIntegration::onClearQueueClicked);
    
    // Update UI when queue changes
    connect(this, &MusicIntegration::queueUpdated, this, &MusicIntegration::updateQueueDisplay);
    connect(this, &MusicIntegration::nowPlayingUpdated, this, &MusicIntegration::updateNowPlayingDisplay);
}

void MusicIntegration::startProgressTracking() {
    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, &MusicIntegration::updateProgress);
    updateTimer->start(100); // Update every 100ms
}

void MusicIntegration::onPlayClicked() {
    try {
        tab->getStatusLabel()->setText("Playing...");
        Logger::info("Play button clicked");
    } catch (const std::exception& e) {
        tab->getStatusLabel()->setText("Error");
        Logger::error("Play error: " + std::string(e.what()));
    }
}

void MusicIntegration::onPauseClicked() {
    try {
        tab->getStatusLabel()->setText("Paused");
        Logger::info("Pause button clicked");
    } catch (const std::exception& e) {
        tab->getStatusLabel()->setText("Error");
        Logger::error("Pause error: " + std::string(e.what()));
    }
}

void MusicIntegration::onSkipClicked() {
    try {
        manager->skipTrack();
        tab->getStatusLabel()->setText("Skipping...");
        emit queueUpdated();
        Logger::info("Skip button clicked");
    } catch (const std::exception& e) {
        tab->getStatusLabel()->setText("Error");
        Logger::error("Skip error: " + std::string(e.what()));
    }
}

void MusicIntegration::onAddToQueueClicked() {
    try {
        QString url = tab->getUrlInput()->text();
        if (url.isEmpty()) {
            tab->getStatusLabel()->setText("Please enter a YouTube URL");
            return;
        }
        
        manager->addTrackByUrl(url.toStdString(), "user");
        tab->getUrlInput()->clear();
        tab->getStatusLabel()->setText("Added to queue");
        
        // Refresh queue display
        emit queueUpdated();
        
        Logger::info("Track added to queue: " + url.toStdString());
    } catch (const std::exception& e) {
        tab->getStatusLabel()->setText("Error adding track");
        Logger::error("Add to queue error: " + std::string(e.what()));
    }
}

void MusicIntegration::onRemoveFromQueueClicked() {
    try {
        int currentRow = tab->getQueueListWidget()->currentRow();
        if (currentRow < 0) {
            tab->getStatusLabel()->setText("Please select a track to remove");
            return;
        }
        
        auto queue = manager->getQueue();
        if (currentRow < (int)queue.size()) {
            manager->removeTrack(queue[currentRow].id);
            tab->getStatusLabel()->setText("Removed from queue");
            
            // Refresh queue display
            emit queueUpdated();
            
            Logger::info("Track removed from queue at index: " + std::to_string(currentRow));
        }
    } catch (const std::exception& e) {
        tab->getStatusLabel()->setText("Error removing track");
        Logger::error("Remove from queue error: " + std::string(e.what()));
    }
}

void MusicIntegration::onClearQueueClicked() {
    try {
        manager->clearQueue();
        tab->getStatusLabel()->setText("Queue cleared");
        
        // Refresh queue display
        emit queueUpdated();
        
        Logger::info("Queue cleared");
    } catch (const std::exception& e) {
        tab->getStatusLabel()->setText("Error clearing queue");
        Logger::error("Clear queue error: " + std::string(e.what()));
    }
}

void MusicIntegration::onVolumeChanged(int volume) {
    try {
        Logger::info("Volume changed to: " + std::to_string(volume));
    } catch (const std::exception& e) {
        Logger::error("Volume change error: " + std::string(e.what()));
    }
}

void MusicIntegration::updateProgress() {
    try {
        auto current = manager->getCurrentTrack();
        if (!current) {
            return;
        }
        
        // Update progress bar (simplified - would need actual playback state)
        tab->getProgressBar()->setValue(0);
        
        // Format duration display
        QString durationStr = QString("%1:%2")
            .arg(current->duration / 60, 2, 10, QChar('0'))
            .arg(current->duration % 60, 2, 10, QChar('0'));
        
        tab->getDurationLabel()->setText(durationStr);
    } catch (const std::exception& e) {
        Logger::error("Progress update error: " + std::string(e.what()));
    }
}

void MusicIntegration::updateQueueDisplay() {
    try {
        auto queue = manager->getQueue();
        tab->getQueueListWidget()->clear();
        
        for (size_t i = 0; i < queue.size(); ++i) {
            QString itemText = QString("[%1] %2 - %3")
                .arg(i + 1)
                .arg(QString::fromStdString(queue[i].title))
                .arg(QString::fromStdString(queue[i].requestedBy));
            
            tab->getQueueListWidget()->addItem(itemText);
        }
        
        Logger::info("Queue display updated: " + std::to_string(queue.size()) + " tracks");
    } catch (const std::exception& e) {
        Logger::error("Queue display update error: " + std::string(e.what()));
    }
}

void MusicIntegration::updateNowPlayingDisplay() {
    try {
        auto current = manager->getCurrentTrack();
        
        if (current) {
            tab->getNowPlayingLabel()->setText(QString::fromStdString(current->title));
            tab->getArtistLabel()->setText(QString::fromStdString(current->author));
            
            Logger::info("Now playing updated: " + current->title);
        } else {
            tab->getNowPlayingLabel()->setText("No song playing");
            tab->getArtistLabel()->setText("");
        }
    } catch (const std::exception& e) {
        Logger::error("Now playing display update error: " + std::string(e.what()));
    }
}
