#pragma once

#include <string>
#include <vector>
#include <memory>
#include "data/Models.h"
#include "APIClient.h"

class SevenTVAPI {
public:
    SevenTVAPI();
    ~SevenTVAPI();
    
    // Emoji operations
    std::vector<Models::Emote> getGlobalEmotes();
    std::vector<Models::Emote> getChannelEmotes(const std::string& channelId);
    
    // Error handling
    std::string getLastError() const;
    bool hasError() const;
    
private:
    std::unique_ptr<APIClient> apiClient;
    std::string lastError;
    
    // Helper methods
    std::vector<Models::Emote> parseEmotes(const json& data);
};
