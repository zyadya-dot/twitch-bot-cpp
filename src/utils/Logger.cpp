#include "utils/Logger.h"
#include <iomanip>
#include <ctime>

std::ofstream Logger::logFile;
Logger::Level Logger::minLevel = Logger::INFO;
bool Logger::initialized = false;

void Logger::init(const std::string& logFilePath) {
    logFile.open(logFilePath, std::ios::app);
    initialized = true;
    info("Logger initialized");
}

void Logger::close() {
    if (logFile.is_open()) {
        info("Logger closing");
        logFile.close();
    }
}

void Logger::debug(const std::string& message) {
    log(DEBUG, message);
}

void Logger::info(const std::string& message) {
    log(INFO, message);
}

void Logger::warning(const std::string& message) {
    log(WARNING, message);
}

void Logger::error(const std::string& message) {
    log(ERROR, message);
}

void Logger::critical(const std::string& message) {
    log(CRITICAL, message);
}

void Logger::setLevel(Level level) {
    minLevel = level;
}

void Logger::log(Level level, const std::string& message) {
    if (level < minLevel) return;
    
    std::string timestamp = getCurrentTimestamp();
    std::string levelStr = levelToString(level);
    std::string logMessage = "[" + timestamp + "] [" + levelStr + "] " + message;
    
    // Console output
    std::cout << logMessage << std::endl;
    
    // File output
    if (initialized && logFile.is_open()) {
        logFile << logMessage << std::endl;
        logFile.flush();
    }
}

std::string Logger::levelToString(Level level) {
    switch (level) {
        case DEBUG: return "DEBUG";
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR: return "ERROR";
        case CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

std::string Logger::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
       << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return ss.str();
}
