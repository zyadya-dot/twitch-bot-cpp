#include "data/Database.h"
#include "utils/Logger.h"
#include <sqlite3.h>
#include <sstream>

class Database::Impl {
public:
    sqlite3* db = nullptr;
    std::string lastError;
    
    ~Impl() {
        if (db) {
            sqlite3_close(db);
        }
    }
};

Database::Database() : pImpl(std::make_unique<Impl>()) {
}

Database::~Database() {
}

bool Database::init(const std::string& dbPath) {
    int rc = sqlite3_open(dbPath.c_str(), &pImpl->db);
    
    if (rc != SQLITE_OK) {
        pImpl->lastError = sqlite3_errmsg(pImpl->db);
        Logger::error("Failed to open database: " + pImpl->lastError);
        return false;
    }
    
    Logger::info("Database opened: " + dbPath);
    createTables();
    migrate();
    
    return true;
}

void Database::close() {
    if (pImpl->db) {
        sqlite3_close(pImpl->db);
        pImpl->db = nullptr;
        Logger::info("Database closed");
    }
}

bool Database::isOpen() const {
    return pImpl->db != nullptr;
}

void Database::createTables() {
    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS music_queue (
            id TEXT PRIMARY KEY,
            youtube_id TEXT NOT NULL,
            title TEXT NOT NULL,
            duration INTEGER,
            author TEXT,
            thumbnail TEXT,
            url TEXT,
            requested_by TEXT,
            position INTEGER,
            added_at TEXT
        );
        
        CREATE TABLE IF NOT EXISTS chat_messages (
            id TEXT PRIMARY KEY,
            username TEXT NOT NULL,
            message TEXT NOT NULL,
            is_bot INTEGER,
            created_at TEXT
        );
        
        CREATE TABLE IF NOT EXISTS tts_settings (
            key TEXT PRIMARY KEY,
            value TEXT
        );
        
        CREATE TABLE IF NOT EXISTS voice_blacklist (
            voice TEXT PRIMARY KEY,
            status TEXT,
            created_at TEXT
        );
        
        CREATE TABLE IF NOT EXISTS user_voices (
            username TEXT PRIMARY KEY,
            voice TEXT,
            assigned_at TEXT
        );
        
        CREATE TABLE IF NOT EXISTS quiz_questions (
            id TEXT PRIMARY KEY,
            quiz_type TEXT,
            question TEXT,
            answer TEXT,
            difficulty TEXT,
            created_at TEXT
        );
        
        CREATE TABLE IF NOT EXISTS quiz_sessions (
            id TEXT PRIMARY KEY,
            quiz_type TEXT,
            question TEXT,
            difficulty TEXT,
            time_limit INTEGER,
            started_at TEXT
        );
        
        CREATE TABLE IF NOT EXISTS leaderboard (
            username TEXT PRIMARY KEY,
            total_points INTEGER,
            questions_answered INTEGER,
            accuracy REAL,
            last_updated TEXT
        );
    )";
    
    executeSQL(sql);
}

void Database::migrate() {
    // Future migration logic
}

bool Database::executeSQL(const std::string& sql) {
    char* errMsg = nullptr;
    int rc = sqlite3_exec(pImpl->db, sql.c_str(), nullptr, nullptr, &errMsg);
    
    if (rc != SQLITE_OK) {
        pImpl->lastError = errMsg ? errMsg : "Unknown error";
        Logger::error("SQL error: " + pImpl->lastError);
        sqlite3_free(errMsg);
        return false;
    }
    
    return true;
}

std::string Database::getLastError() const {
    return pImpl->lastError;
}

// Music operations
void Database::saveMusicQueue(const std::vector<Models::MusicQueueEntry>& queue) {
    executeSQL("DELETE FROM music_queue");
    
    for (const auto& entry : queue) {
        std::stringstream ss;
        ss << "INSERT INTO music_queue VALUES ('"
           << entry.id << "', '"
           << entry.youtubeId << "', '"
           << entry.title << "', "
           << entry.duration << ", '"
           << entry.author << "', '"
           << entry.thumbnail << "', '"
           << entry.url << "', '"
           << entry.requestedBy << "', "
           << entry.position << ", '"
           << entry.addedAt << "')";
        
        executeSQL(ss.str());
    }
}

std::vector<Models::MusicQueueEntry> Database::loadMusicQueue() {
    std::vector<Models::MusicQueueEntry> queue;
    
    sqlite3_stmt* stmt;
    const char* sql = "SELECT * FROM music_queue ORDER BY position";
    
    if (sqlite3_prepare_v2(pImpl->db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Models::MusicQueueEntry entry;
            entry.id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            entry.youtubeId = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            entry.title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            entry.duration = sqlite3_column_int(stmt, 3);
            entry.author = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            entry.thumbnail = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
            entry.url = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));
            entry.requestedBy = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7));
            entry.position = sqlite3_column_int(stmt, 8);
            entry.addedAt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 9));
            
            queue.push_back(entry);
        }
    }
    
    sqlite3_finalize(stmt);
    return queue;
}

void Database::clearMusicQueue() {
    executeSQL("DELETE FROM music_queue");
}

// Chat operations
void Database::saveChatMessage(const Models::ChatMessage& message) {
    std::stringstream ss;
    ss << "INSERT INTO chat_messages VALUES ('"
       << message.id << "', '"
       << message.username << "', '"
       << message.message << "', "
       << (message.isBot ? 1 : 0) << ", '"
       << message.createdAt << "')";
    
    executeSQL(ss.str());
}

std::vector<Models::ChatMessage> Database::loadChatMessages(int limit) {
    std::vector<Models::ChatMessage> messages;
    
    sqlite3_stmt* stmt;
    std::stringstream ss;
    ss << "SELECT * FROM chat_messages ORDER BY created_at DESC LIMIT " << limit;
    
    if (sqlite3_prepare_v2(pImpl->db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Models::ChatMessage msg;
            msg.id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            msg.username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            msg.message = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            msg.isBot = sqlite3_column_int(stmt, 3) != 0;
            msg.createdAt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            
            messages.push_back(msg);
        }
    }
    
    sqlite3_finalize(stmt);
    return messages;
}

void Database::clearChatHistory() {
    executeSQL("DELETE FROM chat_messages");
}

// TTS operations
void Database::saveTTSSettings(const Models::TTSSettingsData& settings) {
    executeSQL("DELETE FROM tts_settings");
    
    std::stringstream ss;
    ss << "INSERT INTO tts_settings VALUES ('alltalk_path', '" << settings.alltalkPath << "')";
    executeSQL(ss.str());
    
    ss.str("");
    ss << "INSERT INTO tts_settings VALUES ('alltalk_url', '" << settings.alltalkUrl << "')";
    executeSQL(ss.str());
    
    ss.str("");
    ss << "INSERT INTO tts_settings VALUES ('is_running', '" << (settings.isRunning ? "1" : "0") << "')";
    executeSQL(ss.str());
}

Models::TTSSettingsData Database::loadTTSSettings() {
    Models::TTSSettingsData settings;
    
    sqlite3_stmt* stmt;
    const char* sql = "SELECT value FROM tts_settings WHERE key = ?";
    
    if (sqlite3_prepare_v2(pImpl->db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, "alltalk_path", -1, SQLITE_STATIC);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            settings.alltalkPath = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        }
    }
    sqlite3_finalize(stmt);
    
    return settings;
}

void Database::saveVoiceBlacklist(const std::vector<Models::VoiceBlacklistEntry>& blacklist) {
    executeSQL("DELETE FROM voice_blacklist");
    
    for (const auto& entry : blacklist) {
        std::stringstream ss;
        ss << "INSERT INTO voice_blacklist VALUES ('" << entry.voice << "', '" << entry.status << "', '" << entry.createdAt << "')";
        executeSQL(ss.str());
    }
}

std::vector<Models::VoiceBlacklistEntry> Database::loadVoiceBlacklist() {
    std::vector<Models::VoiceBlacklistEntry> blacklist;
    
    sqlite3_stmt* stmt;
    const char* sql = "SELECT * FROM voice_blacklist";
    
    if (sqlite3_prepare_v2(pImpl->db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Models::VoiceBlacklistEntry entry;
            entry.voice = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            entry.status = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            entry.createdAt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            
            blacklist.push_back(entry);
        }
    }
    
    sqlite3_finalize(stmt);
    return blacklist;
}

void Database::saveUserVoices(const std::vector<Models::UserVoiceAssignment>& assignments) {
    executeSQL("DELETE FROM user_voices");
    
    for (const auto& assignment : assignments) {
        std::stringstream ss;
        ss << "INSERT INTO user_voices VALUES ('" << assignment.username << "', '" << assignment.voice << "', '" << assignment.assignedAt << "')";
        executeSQL(ss.str());
    }
}

std::vector<Models::UserVoiceAssignment> Database::loadUserVoices() {
    std::vector<Models::UserVoiceAssignment> assignments;
    
    sqlite3_stmt* stmt;
    const char* sql = "SELECT * FROM user_voices";
    
    if (sqlite3_prepare_v2(pImpl->db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Models::UserVoiceAssignment assignment;
            assignment.username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            assignment.voice = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            assignment.assignedAt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            
            assignments.push_back(assignment);
        }
    }
    
    sqlite3_finalize(stmt);
    return assignments;
}

// Quiz operations
void Database::saveQuizQuestion(const Models::QuizQuestion& question) {
    std::stringstream ss;
    ss << "INSERT INTO quiz_questions VALUES ('" << question.id << "', '" << question.quizType << "', '" 
       << question.question << "', '" << question.answer << "', '" << question.difficulty << "', '" << question.createdAt << "')";
    executeSQL(ss.str());
}

std::vector<Models::QuizQuestion> Database::loadQuizQuestions(const std::string& quizType) {
    std::vector<Models::QuizQuestion> questions;
    
    sqlite3_stmt* stmt;
    std::string sql = "SELECT * FROM quiz_questions";
    if (!quizType.empty()) {
        sql += " WHERE quiz_type = '" + quizType + "'";
    }
    
    if (sqlite3_prepare_v2(pImpl->db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Models::QuizQuestion q;
            q.id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            q.quizType = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            q.question = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            q.answer = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            q.difficulty = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            q.createdAt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
            
            questions.push_back(q);
        }
    }
    
    sqlite3_finalize(stmt);
    return questions;
}

void Database::saveQuizSession(const Models::QuizSession& session) {
    // Implementation for saving quiz sessions
}

Models::QuizSession Database::loadQuizSession(const std::string& sessionId) {
    Models::QuizSession session;
    // Implementation for loading quiz sessions
    return session;
}

void Database::saveLeaderboard(const std::vector<Models::LeaderboardEntry>& entries) {
    executeSQL("DELETE FROM leaderboard");
    
    for (const auto& entry : entries) {
        std::stringstream ss;
        ss << "INSERT INTO leaderboard VALUES ('" << entry.username << "', " << entry.totalPoints << ", "
           << entry.questionsAnswered << ", " << entry.accuracy << ", '" << entry.lastUpdated << "')";
        executeSQL(ss.str());
    }
}

std::vector<Models::LeaderboardEntry> Database::loadLeaderboard(int limit) {
    std::vector<Models::LeaderboardEntry> entries;
    
    sqlite3_stmt* stmt;
    std::stringstream ss;
    ss << "SELECT * FROM leaderboard ORDER BY total_points DESC LIMIT " << limit;
    
    if (sqlite3_prepare_v2(pImpl->db, ss.str().c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Models::LeaderboardEntry entry;
            entry.username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            entry.totalPoints = sqlite3_column_int(stmt, 1);
            entry.questionsAnswered = sqlite3_column_int(stmt, 2);
            entry.accuracy = sqlite3_column_double(stmt, 3);
            entry.lastUpdated = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            
            entries.push_back(entry);
        }
    }
    
    sqlite3_finalize(stmt);
    return entries;
}
