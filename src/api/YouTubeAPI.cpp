#include "api/YouTubeAPI.h"
#include "utils/Logger.h"
#include "utils/Helpers.h"
#include <regex>

YouTubeAPI::YouTubeAPI(const std::string& key) : apiKey(key) {
    apiClient = std::make_unique<APIClient>();
}

YouTubeAPI::~YouTubeAPI() {
}

Models::YouTubeMetadata YouTubeAPI::getMetadata(const std::string& url) {
    Models::YouTubeMetadata metadata;
    
    if (!isValidUrl(url)) {
        lastError = "Invalid YouTube URL";
        return metadata;
    }
    
    std::string videoId = extractVideoId(url);
    if (videoId.empty()) {
        lastError = "Could not extract video ID";
        return metadata;
    }
    
    // Build YouTube API URL
    std::string apiUrl = "https://www.googleapis.com/youtube/v3/videos?part=snippet,contentDetails&id=" + 
                         videoId + "&key=" + apiKey;
    
    try {
        json response = apiClient->get(apiUrl);
        
        if (response.contains("items") && response["items"].is_array() && response["items"].size() > 0) {
            auto item = response["items"][0];
            
            metadata.videoId = videoId;
            metadata.title = item["snippet"]["title"].get<std::string>();
            metadata.author = item["snippet"]["channelTitle"].get<std::string>();
            metadata.thumbnail = item["snippet"]["thumbnails"]["high"]["url"].get<std::string>();
            metadata.url = "https://www.youtube.com/watch?v=" + videoId;
            
            // Parse duration
            std::string duration = item["contentDetails"]["duration"].get<std::string>();
            metadata.duration = parseDuration(duration);
            
            Logger::info("YouTube metadata fetched: " + metadata.title);
        } else {
            lastError = "No video found";
        }
    } catch (const std::exception& e) {
        lastError = e.what();
        Logger::error("Failed to fetch YouTube metadata: " + lastError);
    }
    
    return metadata;
}

bool YouTubeAPI::isValidUrl(const std::string& url) const {
    return url.find("youtube.com") != std::string::npos || 
           url.find("youtu.be") != std::string::npos;
}

std::string YouTubeAPI::extractVideoId(const std::string& url) const {
    // Match youtube.com/watch?v=VIDEO_ID
    std::regex youtube_regex("(?:youtube\\.com\\/watch\\?v=|youtu\\.be\\/)([a-zA-Z0-9_-]{11})");
    std::smatch match;
    
    if (std::regex_search(url, match, youtube_regex)) {
        return match[1].str();
    }
    
    return "";
}

int YouTubeAPI::parseDuration(const std::string& isoDuration) const {
    // Parse ISO 8601 duration format (PT1H2M3S)
    int hours = 0, minutes = 0, seconds = 0;
    
    std::regex duration_regex("PT(?:(\\d+)H)?(?:(\\d+)M)?(?:(\\d+)S)?");
    std::smatch match;
    
    if (std::regex_match(isoDuration, match, duration_regex)) {
        if (match[1].matched) hours = std::stoi(match[1].str());
        if (match[2].matched) minutes = std::stoi(match[2].str());
        if (match[3].matched) seconds = std::stoi(match[3].str());
    }
    
    return hours * 3600 + minutes * 60 + seconds;
}

std::string YouTubeAPI::getLastError() const {
    return lastError;
}

bool YouTubeAPI::hasError() const {
    return !lastError.empty();
}
