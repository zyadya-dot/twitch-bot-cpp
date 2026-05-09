#pragma once

#include <string>
#include <map>
#include <memory>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class APIClient {
public:
    APIClient();
    ~APIClient();
    
    // HTTP methods
    json get(const std::string& url, const std::map<std::string, std::string>& headers = {});
    json post(const std::string& url, const json& data, const std::map<std::string, std::string>& headers = {});
    json put(const std::string& url, const json& data, const std::map<std::string, std::string>& headers = {});
    json deleteRequest(const std::string& url, const std::map<std::string, std::string>& headers = {});
    
    // Utility methods
    void setDefaultHeader(const std::string& key, const std::string& value);
    void removeDefaultHeader(const std::string& key);
    void setAPIKey(const std::string& key);
    void setTimeout(int seconds);
    
    // Error handling
    std::string getLastError() const;
    bool hasError() const;
    
private:
    class Impl;
    std::unique_ptr<Impl> pImpl;
    
    std::map<std::string, std::string> defaultHeaders;
    std::string lastError;
    int timeout;
};
