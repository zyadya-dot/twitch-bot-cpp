#include "modules/tts/TTSManager.h"
#include "utils/Logger.h"
#include "utils/Helpers.h"

TTSManager::TTSManager(Database& db) : database(db) {
    loadSettingsFromDatabase();
}

TTSManager::~TTSManager() {
    saveSettingsToDatabase();
}

Models::TTSSettingsData TTSManager::getSettings() {
    return settings;
}

void TTSManager::saveSettings(const Models::TTSSettingsData& newSettings) {
    settings = newSettings;
    saveSettingsToDatabase();
    Logger::info("TTS settings saved");
}

void TTSManager::startServer() {
    settings.isRunning = true;
    saveSettingsToDatabase();
    Logger::info("TTS server started");
}

void TTSManager::stopServer() {
    settings.isRunning = false;
    saveSettingsToDatabase();
    Logger::info("TTS server stopped");
}

bool TTSManager::isServerRunning() const {
    return settings.isRunning;
}

std::vector<Models::Voice> TTSManager::getAvailableVoices() const {
    // This would fetch available voices from AllTalk API
    std::vector<Models::Voice> voices;
    
    // Example voices
    voices.push_back({"1", "Voice 1"});
    voices.push_back({"2", "Voice 2"});
    voices.push_back({"3", "Voice 3"});
    
    return voices;
}

void TTSManager::generateSpeech(const std::string& text, const std::string& voice) {
    Logger::info("Generating speech with voice: " + voice + ", text: " + text);
    // Implementation would call AllTalk API
}

std::vector<Models::VoiceBlacklistEntry> TTSManager::getBlacklist() {
    return database.loadVoiceBlacklist();
}

void TTSManager::addToBlacklist(const std::string& voice) {
    Models::VoiceBlacklistEntry entry;
    entry.voice = voice;
    entry.status = "active";
    entry.createdAt = Helpers::getISOTimestamp();
    
    auto blacklist = getBlacklist();
    blacklist.push_back(entry);
    database.saveVoiceBlacklist(blacklist);
    
    Logger::info("Voice added to blacklist: " + voice);
}

void TTSManager::removeFromBlacklist(const std::string& voice) {
    auto blacklist = getBlacklist();
    auto it = std::find_if(blacklist.begin(), blacklist.end(),
        [&voice](const Models::VoiceBlacklistEntry& e) { return e.voice == voice; });
    
    if (it != blacklist.end()) {
        blacklist.erase(it);
        database.saveVoiceBlacklist(blacklist);
        Logger::info("Voice removed from blacklist: " + voice);
    }
}

std::vector<Models::UserVoiceAssignment> TTSManager::getUserVoices() {
    return database.loadUserVoices();
}

void TTSManager::assignVoiceToUser(const std::string& username, const std::string& voice) {
    Models::UserVoiceAssignment assignment;
    assignment.username = username;
    assignment.voice = voice;
    assignment.assignedAt = Helpers::getISOTimestamp();
    
    auto assignments = getUserVoices();
    
    // Remove existing assignment if any
    auto it = std::find_if(assignments.begin(), assignments.end(),
        [&username](const Models::UserVoiceAssignment& a) { return a.username == username; });
    if (it != assignments.end()) {
        assignments.erase(it);
    }
    
    assignments.push_back(assignment);
    database.saveUserVoices(assignments);
    
    Logger::info("Voice assigned to user: " + username + " -> " + voice);
}

void TTSManager::removeUserVoice(const std::string& username) {
    auto assignments = getUserVoices();
    auto it = std::find_if(assignments.begin(), assignments.end(),
        [&username](const Models::UserVoiceAssignment& a) { return a.username == username; });
    
    if (it != assignments.end()) {
        assignments.erase(it);
        database.saveUserVoices(assignments);
        Logger::info("Voice assignment removed for user: " + username);
    }
}

std::string TTSManager::getLastError() const {
    return lastError;
}

bool TTSManager::hasError() const {
    return !lastError.empty();
}

void TTSManager::loadSettingsFromDatabase() {
    settings = database.loadTTSSettings();
}

void TTSManager::saveSettingsToDatabase() {
    database.saveTTSSettings(settings);
}
