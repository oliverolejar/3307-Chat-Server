cmake_minimum_required(VERSION 3.16)
project(chat_app VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG asio-1-28-0
)
FetchContent_MakeAvailable(asio)

find_package(Threads REQUIRED)
find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

add_library(user_login_lib STATIC
    backend/src/UserManager.cpp
)
target_include_directories(user_login_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(user_login_lib PUBLIC
    nlohmann_json::nlohmann_json
)

add_executable(chat_client
    frontend/main.cpp
    frontend/ChatFrame.cpp
    backend/src/ClientCore.cpp
    backend/src/EventQueue.cpp
)
target_include_directories(chat_client PRIVATE
    ${CMAKE_SOURCE_DIR}/frontend
    ${CMAKE_SOURCE_DIR}/backend/src
    ${asio_SOURCE_DIR}/asio/include
)
target_compile_definitions(chat_client PRIVATE ASIO_STANDALONE)
target_link_libraries(chat_client PRIVATE
    ${wxWidgets_LIBRARIES}
    nlohmann_json::nlohmann_json
    Threads::Threads
)

add_executable(chat_server
    backend/src/Server.cpp
    backend/src/ServerState.cpp
    backend/src/UserManager.cpp
    backend/src/ClientConnection.cpp
)
target_include_directories(chat_server PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(chat_server PRIVATE
    nlohmann_json::nlohmann_json
    Threads::Threads
)

enable_testing()

add_executable(test_user_login
    tests/test_user_login.cpp
)
target_include_directories(test_user_login PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_user_login PRIVATE
    user_login_lib
    GTest::gtest_main
    nlohmann_json::nlohmann_json
)

include(GoogleTest)
gtest_discover_tests(test_user_login)
