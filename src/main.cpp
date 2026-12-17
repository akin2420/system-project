// main.cpp - Entry point for the Student Information System CLI.

#include <string>
#include <vector>

#include "cli.hpp"

int main(int argc, char* argv[]) {
    const std::vector<std::string> args(argv + 1, argv + argc);
    return sis::runCli(args);
}
