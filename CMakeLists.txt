cmake_minimum_required(VERSION 3.16)
project(StudentInformationSystem VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

# Core library: everything except main(), so tests can use it too.
add_library(sis_core
    src/args.cpp
    src/logger.cpp
    src/validator.cpp
)
target_include_directories(sis_core PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

option(BUILD_TESTS "Build unit and integration tests" ON)
if(BUILD_TESTS)
    enable_testing()
    find_package(GTest REQUIRED)

    add_executable(unit_tests tests/test_validator.cpp tests/test_args.cpp)
    target_link_libraries(unit_tests PRIVATE sis_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(unit_tests)
endif()
