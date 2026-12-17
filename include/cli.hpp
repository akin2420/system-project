#pragma once

#include <string>
#include <vector>

namespace sis {

// Exit codes returned by the CLI.
enum ExitCode {
    EXIT_OK = 0,
    EXIT_USAGE = 1,       // wrong command or invalid input
    EXIT_DB_ERROR = 2,    // database connection or query error
    EXIT_NOT_FOUND = 3,   // student does not exist
    EXIT_DUPLICATE = 4    // ID or email already exists
};

// Runs one CLI command, e.g. {"add", "--id", "1001", ...}.
int runCli(const std::vector<std::string>& args);

}  // namespace sis
