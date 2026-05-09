#include "utils/Config.h"
#include "utils/Logger.h"
#include <fstream>

Config& Config::getInstance() {
    static Config instance;
    return instance;
}

Config::Config() : configFile("config.json") {
}

Config::~Config() {
}

bool Config::load(const std::string& file) {
    configFile = file;
    try {
        std::ifstream ifs(configFile);
        if (!ifs.is_open()) {
            Logger::warning("Config file not found: " + configFile);
            return false;
        }
        ifs >> data;
        Logger::info("Config loaded from: " + configFile);
        return true;
    } catch (const std::exception& e) {
        Logger::error("Failed to load config: " + std::string(e.what()));
        return false;
    }
}

bool Config::save() {
    try {
        std::ofstream ofs(configFile);
        if (!ofs.is_open()) {
            Logger::error("Failed to open config file for writing: " + configFile);
            return false;
        }
        ofs << data.dump(2);
        Logger::info("Config saved to: " + configFile);
        return true;
    } catch (const std::exception& e) {
        Logger::error("Failed to save config: " + std::string(e.what()));
        return false;
    }
}

std::string Config::getString(const std::string& key, const std::string& defaultValue) {
    try {
        if (data.contains(key)) {
            return data[key].get<std::string>();
        }
    } catch (...) {
    }
    return defaultValue;
}

int Config::getInt(const std::string& key, int defaultValue) {
    try {
        if (data.contains(key)) {
            return data[key].get<int>();
        }
    } catch (...) {
    }
    return defaultValue;
}

bool Config::getBool(const std::string& key, bool defaultValue) {
    try {
        if (data.contains(key)) {
            return data[key].get<bool>();
        }
    } catch (...) {
    }
    return defaultValue;
}

double Config::getDouble(const std::string& key, double defaultValue) {
    try {
        if (data.contains(key)) {
            return data[key].get<double>();
        }
    } catch (...) {
    }
    return defaultValue;
}

void Config::setString(const std::string& key, const std::string& value) {
    data[key] = value;
}

void Config::setInt(const std::string& key, int value) {
    data[key] = value;
}

void Config::setBool(const std::string& key, bool value) {
    data[key] = value;
}

void Config::setDouble(const std::string& key, double value) {
    data[key] = value;
}

bool Config::hasKey(const std::string& key) const {
    return data.contains(key);
}

void Config::clear() {
    data.clear();
}
