#include "modules/chat/ChatManager.h"
#include "utils/Logger.h"
#include "utils/Helpers.h"

ChatManager::ChatManager(Database& db) : database(db) {
    seventvClient = std::make_unique<class SevenTVAPI>();
    loadMessagesFromDatabase();
}

ChatManager::~ChatManager() {
}

void ChatManager::sendMessage(const std::string& username, const std::string& message, bool isBot) {
    Models::ChatMessage msg;
    msg.id = generateId();
    msg.username = username;
    msg.message = message;
    msg.isBot = isBot;
    msg.createdAt = Helpers::getISOTimestamp();
    
    messages.push_back(msg);
    saveMessageToDatabase(msg);
    
    Logger::info("Message from " + username + ": " + message);
}

std::vector<Models::ChatMessage> ChatManager::getMessages(int limit) {
    std::vector<Models::ChatMessage> result;
    
    int start = std::max(0, (int)messages.size() - limit);
    for (int i = start; i < messages.size(); ++i) {
        result.push_back(messages[i]);
    }
    
    return result;
}

void ChatManager::clearHistory() {
    messages.clear();
    database.clearChatHistory();
    Logger::info("Chat history cleared");
}

void ChatManager::parseEmotes(const std::string& message) {
    // This would parse emotes from the message
    // Implementation depends on specific requirements
}

std::vector<Models::Emote> ChatManager::getGlobalEmotes() {
    return seventvClient->getGlobalEmotes();
}

std::vector<Models::Emote> ChatManager::getChannelEmotes(const std::string& channelId) {
    return seventvClient->getChannelEmotes(channelId);
}

bool ChatManager::is7TVAvailable() const {
    return !seventvClient->hasError();
}

std::string ChatManager::getLastError() const {
    return lastError;
}

bool ChatManager::hasError() const {
    return !lastError.empty();
}

void ChatManager::loadMessagesFromDatabase() {
    messages.clear();
    auto dbMessages = database.loadChatMessages(100);
    for (const auto& msg : dbMessages) {
        messages.push_back(msg);
    }
    Logger::info("Loaded " + std::to_string(messages.size()) + " messages from database");
}

void ChatManager::saveMessageToDatabase(const Models::ChatMessage& message) {
    database.saveChatMessage(message);
}

std::string ChatManager::generateId() {
    return Helpers::generateUUID();
}
