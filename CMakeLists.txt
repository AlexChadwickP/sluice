cmake_minimum_required(VERSION 3.24)
project(sluice LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# GoogleTest
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

# Your real code, shared by the program and the tests
add_library(sluice_core
        sluice_core/parser.cpp
        sluice_core/parser.hpp
        sluice_core/operations.cpp
        sluice_core/operations.hpp
        sluice_core/tokenizer.cpp
        sluice_core/tokenizer.hpp)
target_include_directories(sluice_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(sluice_core PRIVATE -Wall -Wextra)

# The program
add_executable(sluice main.cpp)
target_link_libraries(sluice PRIVATE sluice_core)

# The tests
enable_testing()
add_executable(sluice_tests
        tests/parser_tests.cpp
        tests/operations_tests.cpp
        tests/tokenizer_tests.cpp)
target_link_libraries(sluice_tests PRIVATE sluice_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(sluice_tests)