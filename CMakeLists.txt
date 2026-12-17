cmake_minimum_required(VERSION 3.16)
project(StudentInformationSystem VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

# Core library: everything except main(), so tests can use it too.
add_library(sis_core
    src/args.cpp
    src/cli.cpp
    src/config.cpp
    src/logger.cpp
    src/student_repository.cpp
    src/validator.cpp
)
target_include_directories(sis_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

option(BUILD_TESTS "Build unit and integration tests" ON)
if(BUILD_TESTS)
    enable_testing()
    find_package(GTest REQUIRED)

    add_executable(unit_tests tests/test_validator.cpp tests/test_args.cpp)
    target_link_libraries(unit_tests PRIVATE sis_core GTest::gtest_main)

    add_executable(integration_tests tests/test_repository.cpp)
    target_link_libraries(integration_tests PRIVATE sis_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(unit_tests)
    gtest_discover_tests(integration_tests)
endif()
