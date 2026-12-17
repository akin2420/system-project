#pragma once

#include <stdexcept>
#include <string>

#include "student.hpp"

namespace sis {

// Thrown when user input is not valid.
class ValidationError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Converts text to a positive student ID. Throws ValidationError.
int parseId(const std::string& text);

// Each function throws ValidationError with a clear message.
void validateName(const std::string& field, const std::string& value);
void validateDepartment(const std::string& value);
void validateEmail(const std::string& value);

// Validates every field of a student.
void validateStudent(const Student& student);

}  // namespace sis
