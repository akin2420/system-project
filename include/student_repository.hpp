#pragma once

#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include <pqxx/pqxx>

#include "student.hpp"

namespace sis {

// Thrown when a student with the given ID does not exist.
class NotFoundError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Thrown when a student with the same ID or email already exists.
class DuplicateError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Database access layer for students.
// Every write operation runs inside a transaction:
// commit on success, rollback on any error.
class StudentRepository {
public:
    explicit StudentRepository(const std::string& connectionString);

    void createSchema();

    void add(const Student& student);
    std::vector<Student> list();
    std::optional<Student> findById(int id);
    void update(const Student& student);
    void remove(int id);

    // Adds several students in ONE transaction (all or nothing).
    void addMany(const std::vector<Student>& students);

private:
    pqxx::connection connection_;
};

}  // namespace sis
