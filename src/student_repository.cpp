#include "student_repository.hpp"

#include "logger.hpp"

namespace sis {

namespace {

Student rowToStudent(const pqxx::row& row) {
    Student s;
    s.id = row["id"].as<int>();
    s.name = row["name"].as<std::string>();
    s.surname = row["surname"].as<std::string>();
    s.department = row["department"].as<std::string>();
    s.email = row["email"].as<std::string>();
    return s;
}

void insertStudent(pqxx::work& txn, const Student& s) {
    txn.exec_params(
        "INSERT INTO students (id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        s.id, s.name, s.surname, s.department, s.email);
}

}  // namespace

StudentRepository::StudentRepository(const std::string& connectionString)
    : connection_(connectionString) {
    Logger::info("Connected to database '" + std::string(connection_.dbname()) + "'");
}

void StudentRepository::createSchema() {
    pqxx::work txn(connection_);
    txn.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "  id          INTEGER PRIMARY KEY CHECK (id > 0),"
        "  name        VARCHAR(50) NOT NULL,"
        "  surname     VARCHAR(50) NOT NULL,"
        "  department  VARCHAR(20) NOT NULL,"
        "  email       VARCHAR(100) NOT NULL UNIQUE,"
        "  created_at  TIMESTAMP NOT NULL DEFAULT NOW()"
        ")");
    txn.commit();
}

void StudentRepository::add(const Student& student) {
    addMany({student});
}

void StudentRepository::addMany(const std::vector<Student>& students) {
    pqxx::work txn(connection_);
    try {
        for (const Student& s : students) {
            insertStudent(txn, s);
        }
        txn.commit();
        Logger::info("Transaction committed: added " + std::to_string(students.size()) +
                     " student(s)");
    } catch (const pqxx::unique_violation&) {
        txn.abort();
        Logger::error("Transaction rolled back: duplicate ID or email");
        throw DuplicateError("A student with the same ID or email already exists");
    } catch (...) {
        txn.abort();
        Logger::error("Transaction rolled back");
        throw;
    }
}

std::vector<Student> StudentRepository::list() {
    pqxx::read_transaction txn(connection_);
    std::vector<Student> students;
    for (const auto& row : txn.exec(
             "SELECT id, name, surname, department, email FROM students ORDER BY id")) {
        students.push_back(rowToStudent(row));
    }
    return students;
}

std::optional<Student> StudentRepository::findById(int id) {
    pqxx::read_transaction txn(connection_);
    const pqxx::result result = txn.exec_params(
        "SELECT id, name, surname, department, email FROM students WHERE id = $1", id);
    if (result.empty()) {
        return std::nullopt;
    }
    return rowToStudent(result[0]);
}

void StudentRepository::update(const Student& s) {
    pqxx::work txn(connection_);
    try {
        const pqxx::result result = txn.exec_params(
            "UPDATE students SET name = $2, surname = $3, department = $4, email = $5 "
            "WHERE id = $1",
            s.id, s.name, s.surname, s.department, s.email);
        if (result.affected_rows() == 0) {
            throw NotFoundError("Student " + std::to_string(s.id) + " not found");
        }
        txn.commit();
        Logger::info("Transaction committed: updated student " + std::to_string(s.id));
    } catch (const pqxx::unique_violation&) {
        txn.abort();
        Logger::error("Transaction rolled back: email already used");
        throw DuplicateError("Another student already uses this email");
    } catch (...) {
        txn.abort();
        Logger::error("Transaction rolled back");
        throw;
    }
}

void StudentRepository::remove(int id) {
    pqxx::work txn(connection_);
    try {
        const pqxx::result result =
            txn.exec_params("DELETE FROM students WHERE id = $1", id);
        if (result.affected_rows() == 0) {
            throw NotFoundError("Student " + std::to_string(id) + " not found");
        }
        txn.commit();
        Logger::info("Transaction committed: deleted student " + std::to_string(id));
    } catch (...) {
        txn.abort();
        Logger::error("Transaction rolled back");
        throw;
    }
}

}  // namespace sis
