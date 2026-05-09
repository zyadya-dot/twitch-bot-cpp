#pragma once

#include <string>
#include <memory>
#include "data/Models.h"
#include "APIClient.h"

class YouTubeAPI {
public:
    YouTubeAPI(const std::string& apiKey);
    ~YouTubeAPI();
    
    // Metadata operations
    Models::YouTubeMetadata getMetadata(const std::string& url);
    bool isValidUrl(const std::string& url) const;
    std::string extractVideoId(const std::string& url) const;
    
    // Error handling
    std::string getLastError() const;
    bool hasError() const;
    
private:
    std::unique_ptr<APIClient> apiClient;
    std::string apiKey;
    std::string lastError;
    
    // Helper methods
    int parseDuration(const std::string& isoDuration) const;
    std::string extractYouTubeId(const std::string& url) const;
};
