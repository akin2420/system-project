#include "args.hpp"

#include <algorithm>

#include "validator.hpp"

namespace sis {

std::map<std::string, std::string> parseOptions(const std::vector<std::string>& args,
                                                const std::vector<std::string>& allowed) {
    std::map<std::string, std::string> options;

    for (std::size_t i = 0; i < args.size(); i += 2) {
        const std::string& flag = args[i];
        if (flag.rfind("--", 0) != 0) {
            throw ValidationError("Expected an option like --id, got: '" + flag + "'");
        }

        const std::string key = flag.substr(2);
        if (std::find(allowed.begin(), allowed.end(), key) == allowed.end()) {
            throw ValidationError("Unknown option: " + flag);
        }
        if (i + 1 >= args.size()) {
            throw ValidationError("Missing value for option: " + flag);
        }
        if (options.count(key) != 0) {
            throw ValidationError("Option given twice: " + flag);
        }

        options[key] = args[i + 1];
    }

    return options;
}

}  // namespace sis
