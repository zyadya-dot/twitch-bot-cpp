#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <chrono>
#include <iostream>

class Logger {
public:
    enum Level {
        DEBUG,
        INFO,
        WARNING,
        ERROR,
        CRITICAL
    };
    
    static void init(const std::string& logFile);
    static void close();
    
    static void debug(const std::string& message);
    static void info(const std::string& message);
    static void warning(const std::string& message);
    static void error(const std::string& message);
    static void critical(const std::string& message);
    
    static void setLevel(Level level);
    
private:
    static std::ofstream logFile;
    static Level minLevel;
    static bool initialized;
    
    static void log(Level level, const std::string& message);
    static std::string levelToString(Level level);
    static std::string getCurrentTimestamp();
};
