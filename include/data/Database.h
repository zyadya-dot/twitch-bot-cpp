#pragma once

#include <string>
#include <vector>
#include <memory>
#include "Models.h"

class Database {
public:
    Database();
    ~Database();
    
    // Initialization
    bool init(const std::string& dbPath = "twitch_bot.db");
    void close();
    bool isOpen() const;
    
    // Music operations
    void saveMusicQueue(const std::vector<Models::MusicQueueEntry>& queue);
    std::vector<Models::MusicQueueEntry> loadMusicQueue();
    void clearMusicQueue();
    
    // Chat operations
    void saveChatMessage(const Models::ChatMessage& message);
    std::vector<Models::ChatMessage> loadChatMessages(int limit = 100);
    void clearChatHistory();
    
    // TTS operations
    void saveTTSSettings(const Models::TTSSettingsData& settings);
    Models::TTSSettingsData loadTTSSettings();
    void saveVoiceBlacklist(const std::vector<Models::VoiceBlacklistEntry>& blacklist);
    std::vector<Models::VoiceBlacklistEntry> loadVoiceBlacklist();
    void saveUserVoices(const std::vector<Models::UserVoiceAssignment>& assignments);
    std::vector<Models::UserVoiceAssignment> loadUserVoices();
    
    // Quiz operations
    void saveQuizQuestion(const Models::QuizQuestion& question);
    std::vector<Models::QuizQuestion> loadQuizQuestions(const std::string& quizType = "");
    void saveQuizSession(const Models::QuizSession& session);
    Models::QuizSession loadQuizSession(const std::string& sessionId);
    void saveLeaderboard(const std::vector<Models::LeaderboardEntry>& entries);
    std::vector<Models::LeaderboardEntry> loadLeaderboard(int limit = 100);
    
    // Generic operations
    bool executeSQL(const std::string& sql);
    std::string getLastError() const;
    
private:
    class Impl;
    std::unique_ptr<Impl> pImpl;
    
    void createTables();
    void migrate();
};
