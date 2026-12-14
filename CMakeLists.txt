cmake_minimum_required(VERSION 3.24)
project(SEC6 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
include(FetchContent)

FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(json)

add_library(SEC6_core STATIC
    src/FileWalker.cpp
    src/CommandLineParser.cpp
    src/Scanner.cpp
    src/Lexer.cpp
    src/RuleRepository.cpp
    src/Reporter.cpp)
target_include_directories(SEC6_core PUBLIC include)
target_link_libraries(SEC6_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(SEC6 src/main.cpp)
target_link_libraries(SEC6 PRIVATE SEC6_core)

    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.16.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    enable_testing()
    add_executable(SEC6_tests 
        tests/test_file_walker.cpp
        tests/test_command_line_parser.cpp
        tests/test_scanner.cpp
        tests/test_lexer.cpp
        tests/test_reporter.cpp
        tests/test_rule_repository.cpp)
    target_link_libraries(SEC6_tests PRIVATE SEC6_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(SEC6_tests WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")


file(COPY ${CMAKE_SOURCE_DIR}/rules DESTINATION ${CMAKE_BINARY_DIR})
