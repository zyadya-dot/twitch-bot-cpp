#include "api/APIClient.h"
#include "utils/Logger.h"
#include <curl/curl.h>

// Callback for CURL response
static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
    userp->append((char*)contents, size * nmemb);
    return size * nmemb;
}

class APIClient::Impl {
public:
    CURL* curl = nullptr;
    std::string responseBuffer;
    
    Impl() {
        curl = curl_easy_init();
    }
    
    ~Impl() {
        if (curl) {
            curl_easy_cleanup(curl);
        }
    }
};

APIClient::APIClient() : pImpl(std::make_unique<Impl>()), timeout(30) {
}

APIClient::~APIClient() {
}

json APIClient::get(const std::string& url, const std::map<std::string, std::string>& headers) {
    if (!pImpl->curl) {
        lastError = "CURL not initialized";
        return json::object();
    }
    
    pImpl->responseBuffer.clear();
    
    curl_easy_setopt(pImpl->curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(pImpl->curl, CURLOPT_TIMEOUT, timeout);
    curl_easy_setopt(pImpl->curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(pImpl->curl, CURLOPT_WRITEDATA, &pImpl->responseBuffer);
    
    // Set headers
    struct curl_slist* headerList = nullptr;
    for (const auto& [key, value] : defaultHeaders) {
        std::string header = key + ": " + value;
        headerList = curl_slist_append(headerList, header.c_str());
    }
    for (const auto& [key, value] : headers) {
        std::string header = key + ": " + value;
        headerList = curl_slist_append(headerList, header.c_str());
    }
    
    if (headerList) {
        curl_easy_setopt(pImpl->curl, CURLOPT_HTTPHEADER, headerList);
    }
    
    CURLcode res = curl_easy_perform(pImpl->curl);
    
    if (headerList) {
        curl_slist_free_all(headerList);
    }
    
    if (res != CURLE_OK) {
        lastError = curl_easy_strerror(res);
        Logger::error("GET request failed: " + lastError);
        return json::object();
    }
    
    try {
        return json::parse(pImpl->responseBuffer);
    } catch (const std::exception& e) {
        lastError = e.what();
        Logger::error("Failed to parse JSON response: " + lastError);
        return json::object();
    }
}

json APIClient::post(const std::string& url, const json& data, const std::map<std::string, std::string>& headers) {
    if (!pImpl->curl) {
        lastError = "CURL not initialized";
        return json::object();
    }
    
    pImpl->responseBuffer.clear();
    std::string postData = data.dump();
    
    curl_easy_setopt(pImpl->curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(pImpl->curl, CURLOPT_TIMEOUT, timeout);
    curl_easy_setopt(pImpl->curl, CURLOPT_POSTFIELDS, postData.c_str());
    curl_easy_setopt(pImpl->curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(pImpl->curl, CURLOPT_WRITEDATA, &pImpl->responseBuffer);
    
    // Set headers
    struct curl_slist* headerList = nullptr;
    for (const auto& [key, value] : defaultHeaders) {
        std::string header = key + ": " + value;
        headerList = curl_slist_append(headerList, header.c_str());
    }
    for (const auto& [key, value] : headers) {
        std::string header = key + ": " + value;
        headerList = curl_slist_append(headerList, header.c_str());
    }
    
    if (headerList) {
        curl_easy_setopt(pImpl->curl, CURLOPT_HTTPHEADER, headerList);
    }
    
    CURLcode res = curl_easy_perform(pImpl->curl);
    
    if (headerList) {
        curl_slist_free_all(headerList);
    }
    
    if (res != CURLE_OK) {
        lastError = curl_easy_strerror(res);
        Logger::error("POST request failed: " + lastError);
        return json::object();
    }
    
    try {
        return json::parse(pImpl->responseBuffer);
    } catch (const std::exception& e) {
        lastError = e.what();
        Logger::error("Failed to parse JSON response: " + lastError);
        return json::object();
    }
}

json APIClient::put(const std::string& url, const json& data, const std::map<std::string, std::string>& headers) {
    if (!pImpl->curl) {
        lastError = "CURL not initialized";
        return json::object();
    }
    
    pImpl->responseBuffer.clear();
    std::string putData = data.dump();
    
    curl_easy_setopt(pImpl->curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(pImpl->curl, CURLOPT_TIMEOUT, timeout);
    curl_easy_setopt(pImpl->curl, CURLOPT_CUSTOMREQUEST, "PUT");
    curl_easy_setopt(pImpl->curl, CURLOPT_POSTFIELDS, putData.c_str());
    curl_easy_setopt(pImpl->curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(pImpl->curl, CURLOPT_WRITEDATA, &pImpl->responseBuffer);
    
    // Set headers
    struct curl_slist* headerList = nullptr;
    for (const auto& [key, value] : defaultHeaders) {
        std::string header = key + ": " + value;
        headerList = curl_slist_append(headerList, header.c_str());
    }
    for (const auto& [key, value] : headers) {
        std::string header = key + ": " + value;
        headerList = curl_slist_append(headerList, header.c_str());
    }
    
    if (headerList) {
        curl_easy_setopt(pImpl->curl, CURLOPT_HTTPHEADER, headerList);
    }
    
    CURLcode res = curl_easy_perform(pImpl->curl);
    
    if (headerList) {
        curl_slist_free_all(headerList);
    }
    
    if (res != CURLE_OK) {
        lastError = curl_easy_strerror(res);
        Logger::error("PUT request failed: " + lastError);
        return json::object();
    }
    
    try {
        return json::parse(pImpl->responseBuffer);
    } catch (const std::exception& e) {
        lastError = e.what();
        Logger::error("Failed to parse JSON response: " + lastError);
        return json::object();
    }
}

json APIClient::deleteRequest(const std::string& url, const std::map<std::string, std::string>& headers) {
    if (!pImpl->curl) {
        lastError = "CURL not initialized";
        return json::object();
    }
    
    pImpl->responseBuffer.clear();
    
    curl_easy_setopt(pImpl->curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(pImpl->curl, CURLOPT_TIMEOUT, timeout);
    curl_easy_setopt(pImpl->curl, CURLOPT_CUSTOMREQUEST, "DELETE");
    curl_easy_setopt(pImpl->curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(pImpl->curl, CURLOPT_WRITEDATA, &pImpl->responseBuffer);
    
    // Set headers
    struct curl_slist* headerList = nullptr;
    for (const auto& [key, value] : defaultHeaders) {
        std::string header = key + ": " + value;
        headerList = curl_slist_append(headerList, header.c_str());
    }
    for (const auto& [key, value] : headers) {
        std::string header = key + ": " + value;
        headerList = curl_slist_append(headerList, header.c_str());
    }
    
    if (headerList) {
        curl_easy_setopt(pImpl->curl, CURLOPT_HTTPHEADER, headerList);
    }
    
    CURLcode res = curl_easy_perform(pImpl->curl);
    
    if (headerList) {
        curl_slist_free_all(headerList);
    }
    
    if (res != CURLE_OK) {
        lastError = curl_easy_strerror(res);
        Logger::error("DELETE request failed: " + lastError);
        return json::object();
    }
    
    try {
        return json::parse(pImpl->responseBuffer);
    } catch (const std::exception& e) {
        lastError = e.what();
        Logger::error("Failed to parse JSON response: " + lastError);
        return json::object();
    }
}

void APIClient::setDefaultHeader(const std::string& key, const std::string& value) {
    defaultHeaders[key] = value;
}

void APIClient::removeDefaultHeader(const std::string& key) {
    defaultHeaders.erase(key);
}

void APIClient::setAPIKey(const std::string& key) {
    setDefaultHeader("Authorization", "Bearer " + key);
}

void APIClient::setTimeout(int seconds) {
    timeout = seconds;
}

std::string APIClient::getLastError() const {
    return lastError;
}

bool APIClient::hasError() const {
    return !lastError.empty();
}
