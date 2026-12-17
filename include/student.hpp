#pragma once

#include <string>

namespace sis {

struct Student {
    int id = 0;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
};

}  // namespace sis
