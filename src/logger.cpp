#include "logger.hpp"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>

namespace sis {

namespace {

std::string timestamp() {
    std::time_t now = std::time(nullptr);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return buffer;
}

}  // namespace

void Logger::info(const std::string& message) {
    write("INFO", message);
}

void Logger::error(const std::string& message) {
    write("ERROR", message);
}

void Logger::write(const std::string& level, const std::string& message) {
    const std::string line = "[" + timestamp() + "] [" + level + "] " + message;

    // Errors are always shown to the user; info messages only go to the log file.
    if (level == "ERROR") {
        std::cerr << line << '\n';
    }

    if (const char* path = std::getenv("SIS_LOG_FILE")) {
        std::ofstream file(path, std::ios::app);
        if (file) {
            file << line << '\n';
        }
    }
}

}  // namespace sis
