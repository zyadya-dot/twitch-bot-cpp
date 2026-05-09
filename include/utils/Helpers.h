#pragma once

#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>

namespace Helpers {

// String utilities
std::string trim(const std::string& str);
std::string toLower(const std::string& str);
std::string toUpper(const std::string& str);
std::vector<std::string> split(const std::string& str, char delimiter);
std::string join(const std::vector<std::string>& vec, const std::string& delimiter);
bool startsWith(const std::string& str, const std::string& prefix);
bool endsWith(const std::string& str, const std::string& suffix);
std::string replace(std::string str, const std::string& from, const std::string& to);

// UUID generation
std::string generateUUID();

// Timestamp utilities
std::string getCurrentTimestamp();
std::string getISOTimestamp();
long long getCurrentUnixTimestamp();

// URL utilities
std::string urlEncode(const std::string& str);
std::string urlDecode(const std::string& str);

// File utilities
bool fileExists(const std::string& path);
std::string readFile(const std::string& path);
void writeFile(const std::string& path, const std::string& content);
std::string getFileExtension(const std::string& path);

// Random utilities
int randomInt(int min, int max);
double randomDouble(double min, double max);

}  // namespace Helpers
