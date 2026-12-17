#include "cli.hpp"

#include <iomanip>
#include <iostream>
#include <map>

#include "args.hpp"
#include "config.hpp"
#include "logger.hpp"
#include "student_repository.hpp"
#include "validator.hpp"
#include "version.hpp"

namespace sis {

namespace {

void printUsage() {
    std::cout << "Student Information System v" << VERSION << "\n\n"
              << "Usage:\n"
              << "  sis add    --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
              << "  sis list\n"
              << "  sis update --id <id> [--name ..] [--surname ..] [--dept ..] [--email ..]\n"
              << "  sis delete --id <id>\n"
              << "  sis --help\n";
}

std::string require(const std::map<std::string, std::string>& options, const std::string& key) {
    auto it = options.find(key);
    if (it == options.end()) {
        throw ValidationError("Missing required option: --" + key);
    }
    return it->second;
}

void printTable(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }
    std::cout << std::left << std::setw(8) << "ID" << std::setw(15) << "NAME"
              << std::setw(15) << "SURNAME" << std::setw(10) << "DEPT"
              << "EMAIL\n";
    for (const Student& s : students) {
        std::cout << std::left << std::setw(8) << s.id << std::setw(15) << s.name
                  << std::setw(15) << s.surname << std::setw(10) << s.department
                  << s.email << '\n';
    }
    std::cout << students.size() << " student(s)\n";
}

int cmdAdd(StudentRepository& repo, const std::vector<std::string>& rest) {
    auto options = parseOptions(rest, {"id", "name", "surname", "dept", "email"});
    Student s;
    s.id = parseId(require(options, "id"));
    s.name = require(options, "name");
    s.surname = require(options, "surname");
    s.department = require(options, "dept");
    s.email = require(options, "email");
    validateStudent(s);

    repo.add(s);
    std::cout << "Student " << s.id << " added.\n";
    return EXIT_OK;
}

int cmdList(StudentRepository& repo) {
    printTable(repo.list());
    return EXIT_OK;
}

int cmdUpdate(StudentRepository& repo, const std::vector<std::string>& rest) {
    auto options = parseOptions(rest, {"id", "name", "surname", "dept", "email"});
    const int id = parseId(require(options, "id"));
    if (options.size() < 2) {
        throw ValidationError("Nothing to update: give at least one of --name --surname --dept --email");
    }

    auto existing = repo.findById(id);
    if (!existing) {
        throw NotFoundError("Student " + std::to_string(id) + " not found");
    }

    Student s = *existing;
    if (options.count("name")) s.name = options["name"];
    if (options.count("surname")) s.surname = options["surname"];
    if (options.count("dept")) s.department = options["dept"];
    if (options.count("email")) s.email = options["email"];
    validateStudent(s);

    repo.update(s);
    std::cout << "Student " << id << " updated.\n";
    return EXIT_OK;
}

int cmdDelete(StudentRepository& repo, const std::vector<std::string>& rest) {
    auto options = parseOptions(rest, {"id"});
    const int id = parseId(require(options, "id"));
    repo.remove(id);
    std::cout << "Student " << id << " deleted.\n";
    return EXIT_OK;
}

}  // namespace

int runCli(const std::vector<std::string>& args) {
    if (args.empty()) {
        printUsage();
        return EXIT_USAGE;
    }

    const std::string& command = args[0];
    if (command == "--help" || command == "-h") {
        printUsage();
        return EXIT_OK;
    }
    if (command != "add" && command != "list" && command != "update" && command != "delete") {
        std::cerr << "Unknown command: " << command << "\n\n";
        printUsage();
        return EXIT_USAGE;
    }

    const std::vector<std::string> rest(args.begin() + 1, args.end());

    try {
        StudentRepository repo(connectionStringFromEnv());
        repo.createSchema();

        if (command == "add") return cmdAdd(repo, rest);
        if (command == "list") return cmdList(repo);
        if (command == "update") return cmdUpdate(repo, rest);
        return cmdDelete(repo, rest);
    } catch (const ValidationError& e) {
        Logger::error("Invalid input: " + std::string(e.what()));
        return EXIT_USAGE;
    } catch (const NotFoundError& e) {
        Logger::error(e.what());
        return EXIT_NOT_FOUND;
    } catch (const DuplicateError& e) {
        Logger::error(e.what());
        return EXIT_DUPLICATE;
    } catch (const pqxx::broken_connection& e) {
        Logger::error("Cannot connect to database: " + std::string(e.what()));
        return EXIT_DB_ERROR;
    } catch (const std::exception& e) {
        Logger::error("Database error: " + std::string(e.what()));
        return EXIT_DB_ERROR;
    }
}

}  // namespace sis
