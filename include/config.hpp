#pragma once

#include <string>

namespace sis {

// Builds a PostgreSQL connection string from environment variables:
// DB_HOST, DB_PORT, DB_USER, DB_PASSWORD, DB_NAME.
std::string connectionStringFromEnv();

}  // namespace sis
