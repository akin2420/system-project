#include "validator.hpp"

#include <cctype>
#include <regex>

namespace sis {

int parseId(const std::string& text) {
    if (text.empty()) {
        throw ValidationError("ID must not be empty");
    }
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw ValidationError("ID must be a positive number: '" + text + "'");
        }
    }
    if (text.size() > 9) {
        throw ValidationError("ID is too large: '" + text + "'");
    }
    const int id = std::stoi(text);
    if (id <= 0) {
        throw ValidationError("ID must be greater than 0");
    }
    return id;
}

void validateName(const std::string& field, const std::string& value) {
    if (value.empty()) {
        throw ValidationError(field + " must not be empty");
    }
    if (value.size() > 50) {
        throw ValidationError(field + " must be at most 50 characters");
    }
    for (char c : value) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            throw ValidationError(field + " must not contain digits: '" + value + "'");
        }
    }
}

void validateDepartment(const std::string& value) {
    if (value.empty()) {
        throw ValidationError("Department must not be empty");
    }
    if (value.size() > 20) {
        throw ValidationError("Department must be at most 20 characters");
    }
}

void validateEmail(const std::string& value) {
    static const std::regex pattern(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    if (!std::regex_match(value, pattern)) {
        throw ValidationError("Invalid email address: '" + value + "'");
    }
}

void validateStudent(const Student& student) {
    if (student.id <= 0) {
        throw ValidationError("ID must be greater than 0");
    }
    validateName("Name", student.name);
    validateName("Surname", student.surname);
    validateDepartment(student.department);
    validateEmail(student.email);
}

}  // namespace sis
