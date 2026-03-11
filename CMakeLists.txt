cmake_minimum_required(VERSION 3.16)
project(user_login VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source library for User Story #2: User Login / Identity
add_library(user_login_lib STATIC
    src/UserManager.cpp
)
target_include_directories(user_login_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(user_login_lib PUBLIC
    nlohmann_json::nlohmann_json
)

# Enable testing
enable_testing()

# Fetch Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# Fetch nlohmann/json for ChatMessage toJson/fromJson support
FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(nlohmann_json)

# Test executable for User Story #2
add_executable(test_user_login
    tests/test_user_login.cpp
)
target_include_directories(test_user_login PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(test_user_login PRIVATE
    user_login_lib
    GTest::gtest_main
    nlohmann_json::nlohmann_json
)

include(GoogleTest)
gtest_discover_tests(test_user_login)
