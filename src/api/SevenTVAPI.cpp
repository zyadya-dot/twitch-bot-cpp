#include "api/SevenTVAPI.h"
#include "utils/Logger.h"

SevenTVAPI::SevenTVAPI() {
    apiClient = std::make_unique<APIClient>();
}

SevenTVAPI::~SevenTVAPI() {
}

std::vector<Models::Emote> SevenTVAPI::getGlobalEmotes() {
    std::vector<Models::Emote> emotes;
    
    try {
        json response = apiClient->get("https://api.7tv.app/v2/emotes/global");
        
        if (response.contains("emotes") && response["emotes"].is_array()) {
            emotes = parseEmotes(response["emotes"]);
            Logger::info("Loaded " + std::to_string(emotes.size()) + " global 7TV emotes");
        }
    } catch (const std::exception& e) {
        lastError = e.what();
        Logger::error("Failed to fetch global emotes: " + lastError);
    }
    
    return emotes;
}

std::vector<Models::Emote> SevenTVAPI::getChannelEmotes(const std::string& channelId) {
    std::vector<Models::Emote> emotes;
    
    try {
        std::string url = "https://api.7tv.app/v2/users/" + channelId + "/emotes";
        json response = apiClient->get(url);
        
        if (response.is_array()) {
            emotes = parseEmotes(response);
            Logger::info("Loaded " + std::to_string(emotes.size()) + " channel 7TV emotes");
        }
    } catch (const std::exception& e) {
        lastError = e.what();
        Logger::error("Failed to fetch channel emotes: " + lastError);
    }
    
    return emotes;
}

std::vector<Models::Emote> SevenTVAPI::parseEmotes(const json& data) {
    std::vector<Models::Emote> emotes;
    
    try {
        for (const auto& item : data) {
            Models::Emote emote;
            emote.id = item["id"].get<std::string>();
            emote.name = item["name"].get<std::string>();
            emote.animated = item.contains("animated") && item["animated"].get<bool>();
            
            // Build CDN URL
            std::string cdnUrl = "https://cdn.7tv.app/emotes/" + emote.id;
            if (emote.animated) {
                emote.url = cdnUrl + "/4x.gif";
            } else {
                emote.url = cdnUrl + "/4x.webp";
            }
            
            emotes.push_back(emote);
        }
    } catch (const std::exception& e) {
        Logger::error("Failed to parse emotes: " + std::string(e.what()));
    }
    
    return emotes;
}

std::string SevenTVAPI::getLastError() const {
    return lastError;
}

bool SevenTVAPI::hasError() const {
    return !lastError.empty();
}
