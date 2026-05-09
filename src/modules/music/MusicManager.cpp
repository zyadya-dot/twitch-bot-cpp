#include "modules/music/MusicManager.h"
#include "utils/Logger.h"
#include "utils/Helpers.h"

MusicManager::MusicManager(Database& db, const std::string& youtubeApiKey) 
    : database(db) {
    youtubeClient = std::make_unique<YouTubeAPI>(youtubeApiKey);
    loadQueueFromDatabase();
}

MusicManager::~MusicManager() {
    saveQueueToDatabase();
}

void MusicManager::addTrackByUrl(const std::string& url, const std::string& username) {
    if (!isValidUrl(url)) {
        lastError = "Invalid YouTube URL";
        Logger::error(lastError);
        return;
    }
    
    Models::YouTubeMetadata metadata = youtubeClient->getMetadata(url);
    if (youtubeClient->hasError()) {
        lastError = youtubeClient->getLastError();
        return;
    }
    
    Models::MusicQueueEntry entry;
    entry.id = generateId();
    entry.youtubeId = metadata.videoId;
    entry.title = metadata.title;
    entry.duration = metadata.duration;
    entry.author = metadata.author;
    entry.thumbnail = metadata.thumbnail;
    entry.url = metadata.url;
    entry.requestedBy = username;
    entry.position = queue.size();
    entry.addedAt = Helpers::getISOTimestamp();
    
    addTrack(entry);
}

void MusicManager::addTrack(const Models::MusicQueueEntry& entry) {
    queue.push_back(entry);
    saveQueueToDatabase();
    Logger::info("Track added: " + entry.title);
}

void MusicManager::removeTrack(const std::string& id) {
    auto it = std::find_if(queue.begin(), queue.end(), 
        [&id](const Models::MusicQueueEntry& e) { return e.id == id; });
    
    if (it != queue.end()) {
        queue.erase(it);
        saveQueueToDatabase();
        Logger::info("Track removed: " + id);
    } else {
        lastError = "Track not found";
    }
}

void MusicManager::skipTrack() {
    if (!queue.empty()) {
        queue.pop_front();
        saveQueueToDatabase();
        Logger::info("Track skipped");
    }
}

void MusicManager::clearQueue() {
    queue.clear();
    saveQueueToDatabase();
    Logger::info("Queue cleared");
}

void MusicManager::reorderQueue(int fromIndex, int toIndex) {
    if (fromIndex < 0 || fromIndex >= queue.size() || 
        toIndex < 0 || toIndex >= queue.size()) {
        lastError = "Invalid indices";
        return;
    }
    
    auto entry = queue[fromIndex];
    queue.erase(queue.begin() + fromIndex);
    queue.insert(queue.begin() + toIndex, entry);
    
    saveQueueToDatabase();
    Logger::info("Queue reordered");
}

std::vector<Models::MusicQueueEntry> MusicManager::getQueue() const {
    return std::vector<Models::MusicQueueEntry>(queue.begin(), queue.end());
}

Models::MusicQueueEntry* MusicManager::getCurrentTrack() {
    if (queue.empty()) return nullptr;
    return &queue.front();
}

int MusicManager::getQueueLength() const {
    return queue.size();
}

bool MusicManager::isValidUrl(const std::string& url) const {
    return youtubeClient->isValidUrl(url);
}

Models::YouTubeMetadata MusicManager::getMetadata(const std::string& url) {
    return youtubeClient->getMetadata(url);
}

std::string MusicManager::getLastError() const {
    return lastError;
}

bool MusicManager::hasError() const {
    return !lastError.empty();
}

void MusicManager::loadQueueFromDatabase() {
    queue.clear();
    auto queueData = database.loadMusicQueue();
    for (const auto& entry : queueData) {
        queue.push_back(entry);
    }
    Logger::info("Queue loaded from database: " + std::to_string(queue.size()) + " tracks");
}

void MusicManager::saveQueueToDatabase() {
    std::vector<Models::MusicQueueEntry> queueVec(queue.begin(), queue.end());
    database.saveMusicQueue(queueVec);
}

std::string MusicManager::generateId() {
    return Helpers::generateUUID();
}
