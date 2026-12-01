// main.cpp - Entry point for the Student Information System CLI.
// Week 1 skeleton: parses the command name and prints usage.
// CRUD commands are implemented in Week 3.

#include <iostream>
#include <string>

#include "version.hpp"

namespace {

void printUsage() {
    std::cout << "Student Information System v" << sis::VERSION << "\n\n"
              << "Usage:\n"
              << "  sis add    --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
              << "  sis list\n"
              << "  sis update --id <id> [--name ..] [--surname ..] [--dept ..] [--email ..]\n"
              << "  sis delete --id <id>\n"
              << "  sis --help\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }

    const std::string command = argv[1];

    if (command == "--help" || command == "-h") {
        printUsage();
        return 0;
    }

    if (command == "add" || command == "list" || command == "update" || command == "delete") {
        std::cout << "Command '" << command << "' is not implemented yet.\n";
        return 0;
    }

    std::cerr << "Unknown command: " << command << "\n\n";
    printUsage();
    return 1;
}
