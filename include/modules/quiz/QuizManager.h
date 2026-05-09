#pragma once

#include <string>
#include <vector>
#include <memory>
#include "data/Models.h"
#include "data/Database.h"
#include "QuizEngine.h"

class QuizManager {
public:
    QuizManager(Database& db);
    ~QuizManager();
    
    // Question operations
    std::vector<Models::QuizQuestion> getQuestions(const std::string& quizType = "", const std::string& difficulty = "");
    void addQuestion(const Models::QuizQuestion& question);
    
    // Quiz session operations
    Models::QuizSession launchAnagramQuiz();
    Models::QuizSession launchClassicQuiz();
    void submitAnswer(const std::string& sessionId, const std::string& username, const std::string& answer);
    Models::QuizSession getSessionResults(const std::string& sessionId);
    
    // Leaderboard operations
    std::vector<Models::LeaderboardEntry> getLeaderboard(int limit = 100);
    void updateLeaderboard(const std::string& username, int points);
    
    // Error handling
    std::string getLastError() const;
    bool hasError() const;
    
private:
    Database& database;
    std::unique_ptr<QuizEngine> engine;
    std::string lastError;
    
    Models::QuizQuestion selectRandomQuestion(const std::string& quizType);
};
