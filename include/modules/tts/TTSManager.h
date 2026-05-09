#pragma once

#include <string>
#include <vector>
#include <memory>
#include "data/Models.h"
#include "data/Database.h"

class TTSManager {
public:
    TTSManager(Database& db);
    ~TTSManager();
    
    // Settings operations
    Models::TTSSettingsData getSettings();
    void saveSettings(const Models::TTSSettingsData& settings);
    
    // Server control
    void startServer();
    void stopServer();
    bool isServerRunning() const;
    
    // Voice operations
    std::vector<Models::Voice> getAvailableVoices() const;
    void generateSpeech(const std::string& text, const std::string& voice);
    
    // Blacklist operations
    std::vector<Models::VoiceBlacklistEntry> getBlacklist();
    void addToBlacklist(const std::string& voice);
    void removeFromBlacklist(const std::string& voice);
    
    // User voice assignments
    std::vector<Models::UserVoiceAssignment> getUserVoices();
    void assignVoiceToUser(const std::string& username, const std::string& voice);
    void removeUserVoice(const std::string& username);
    
    // Error handling
    std::string getLastError() const;
    bool hasError() const;
    
private:
    Database& database;
    Models::TTSSettingsData settings;
    std::string lastError;
    
    void loadSettingsFromDatabase();
    void saveSettingsToDatabase();
};
