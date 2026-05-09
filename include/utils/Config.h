#pragma once

#include <string>
#include <map>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class Config {
public:
    static Config& getInstance();
    
    bool load(const std::string& configFile);
    bool save();
    
    // Getters
    std::string getString(const std::string& key, const std::string& defaultValue = "");
    int getInt(const std::string& key, int defaultValue = 0);
    bool getBool(const std::string& key, bool defaultValue = false);
    double getDouble(const std::string& key, double defaultValue = 0.0);
    
    // Setters
    void setString(const std::string& key, const std::string& value);
    void setInt(const std::string& key, int value);
    void setBool(const std::string& key, bool value);
    void setDouble(const std::string& key, double value);
    
    // Utility
    bool hasKey(const std::string& key) const;
    void clear();
    
private:
    Config();
    ~Config();
    
    json data;
    std::string configFile;
    
    // Singleton
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;
};
