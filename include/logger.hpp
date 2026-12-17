#pragma once

#include <string>

namespace sis {

// Simple logger.
// ERROR messages are printed to stderr. If the SIS_LOG_FILE environment
// variable is set, every message (INFO and ERROR) is appended to that file.
class Logger {
public:
    static void info(const std::string& message);
    static void error(const std::string& message);

private:
    static void write(const std::string& level, const std::string& message);
};

}  // namespace sis
