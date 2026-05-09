#pragma once

#include <string>
#include <vector>
#include <memory>
#include <deque>
#include "data/Models.h"
#include "api/SevenTVAPI.h"
#include "data/Database.h"

class ChatManager {
public:
    ChatManager(Database& db);
    ~ChatManager();
    
    // Message operations
    void sendMessage(const std::string& username, const std::string& message, bool isBot = false);
    std::vector<Models::ChatMessage> getMessages(int limit = 50);
    void clearHistory();
    
    // Emoji operations
    void parseEmotes(const std::string& message);
    std::vector<Models::Emote> getGlobalEmotes();
    std::vector<Models::Emote> getChannelEmotes(const std::string& channelId);
    
    // Status
    bool is7TVAvailable() const;
    
    // Error handling
    std::string getLastError() const;
    bool hasError() const;
    
private:
    Database& database;
    std::unique_ptr<class SevenTVAPI> seventvClient;
    std::deque<Models::ChatMessage> messages;
    std::string lastError;
    
    void loadMessagesFromDatabase();
    void saveMessageToDatabase(const Models::ChatMessage& message);
    std::string generateId();
};
