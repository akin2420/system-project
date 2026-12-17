#pragma once

#include <map>
#include <string>
#include <vector>

namespace sis {

// Parses options like: --id 1001 --name Ali
// into a map: {"id": "1001", "name": "Ali"}.
// Throws ValidationError for unknown options, missing values or duplicates.
std::map<std::string, std::string> parseOptions(const std::vector<std::string>& args,
                                                const std::vector<std::string>& allowed);

}  // namespace sis
