#pragma once

#include <string>
#include <vector>
#include <ctime>
#include <optional>

namespace Models {

// ============ Music Module ============

struct MusicQueueEntry {
    std::string id;
    std::string youtubeId;
    std::string title;
    int duration;  // seconds
    std::string author;
    std::string thumbnail;
    std::string url;
    std::string requestedBy;
    int position;
    std::string addedAt;  // ISO timestamp
};

// ============ Chat Module ============

struct EmoteReference {
    std::string name;
    std::string url;
    struct {
        int start;
        int end;
    } position;
};

struct ChatMessage {
    std::string id;
    std::string username;
    std::string message;
    bool isBot;
    std::string createdAt;  // ISO timestamp
    std::vector<EmoteReference> emotes;
};

struct Emote {
    std::string id;
    std::string name;
    bool animated;
    std::string url;
};

// ============ TTS Module ============

struct TTSSettingsData {
    std::string alltalkPath;
    std::string alltalkUrl;
    bool isRunning;
};

struct VoiceBlacklistEntry {
    std::string voice;
    std::string status;  // "active" or "inactive"
    std::string createdAt;
};

struct Voice {
    std::string id;
    std::string name;
};

struct UserVoiceAssignment {
    std::string username;
    std::string voice;
    std::string assignedAt;
};

// ============ Quiz Module ============

struct QuizQuestion {
    std::string id;
    std::string quizType;  // "anagram" or "classic"
    std::string question;
    std::string answer;
    std::vector<std::string> options;  // For classic mode
    std::string difficulty;  // "easy", "medium", "hard"
    std::string createdAt;
};

struct QuizResponse {
    std::string username;
    std::string answer;
    bool isCorrect;
    int timeToAnswer;  // milliseconds
    int points;
};

struct QuizSession {
    std::string id;
    std::string quizType;
    std::string question;
    std::string difficulty;
    int timeLimit;  // seconds
    std::string startedAt;
    std::vector<QuizResponse> responses;
};

struct LeaderboardEntry {
    std::string username;
    int totalPoints;
    int questionsAnswered;
    double accuracy;  // percentage
    std::string lastUpdated;
};

// ============ API Responses ============

struct YouTubeMetadata {
    std::string videoId;
    std::string title;
    int duration;
    std::string author;
    std::string thumbnail;
    std::string url;
};

struct APIResponse {
    bool success;
    std::string error;
    std::string timestamp;
};

}  // namespace Models
