#pragma once

#include <string>
#include <vector>
#include <memory>
#include <deque>
#include "data/Models.h"
#include "api/YouTubeAPI.h"
#include "data/Database.h"

class MusicManager {
public:
    MusicManager(Database& db, const std::string& youtubeApiKey);
    ~MusicManager();
    
    // Queue operations
    void addTrackByUrl(const std::string& url, const std::string& username);
    void addTrack(const Models::MusicQueueEntry& entry);
    void removeTrack(const std::string& id);
    void skipTrack();
    void clearQueue();
    void reorderQueue(int fromIndex, int toIndex);
    
    // Query operations
    std::vector<Models::MusicQueueEntry> getQueue() const;
    Models::MusicQueueEntry* getCurrentTrack();
    int getQueueLength() const;
    
    // Validation
    bool isValidUrl(const std::string& url) const;
    Models::YouTubeMetadata getMetadata(const std::string& url);
    
    // Error handling
    std::string getLastError() const;
    bool hasError() const;
    
private:
    Database& database;
    std::unique_ptr<YouTubeAPI> youtubeClient;
    std::deque<Models::MusicQueueEntry> queue;
    std::string lastError;
    
    void loadQueueFromDatabase();
    void saveQueueToDatabase();
    std::string generateId();
};
