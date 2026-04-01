cmake_minimum_required(VERSION 3.16)
project(chat_app VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set policy for FetchContent timestamp behavior
cmake_policy(SET CMP0135 NEW)

include(FetchContent)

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

# Backend library for server components and tests
add_library(backend_lib STATIC
    backend/src/ServerState.cpp
    backend/src/UserManager.cpp
    backend/src/ClientConnection.cpp
)
target_include_directories(backend_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(backend_lib PUBLIC
    nlohmann_json::nlohmann_json
    Threads::Threads
)

add_executable(chat_client
    frontend/main.cpp
    frontend/ChatFrame.cpp
    frontend/LoginFrame.cpp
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

# Test: Multi-client server
add_executable(test_multi_client_server
    tests/test_multi_client_server.cpp
)
target_include_directories(test_multi_client_server PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_multi_client_server PRIVATE
    backend_lib
)
add_test(NAME test_multi_client_server COMMAND test_multi_client_server)

# Test: User identity
add_executable(test_user_identity
    tests/test_user_identity.cpp
)
target_include_directories(test_user_identity PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_user_identity PRIVATE
    backend_lib
)
add_test(NAME test_user_identity COMMAND test_user_identity)

# Test: Default room chat
add_executable(test_default_room_chat
    tests/test_default_room_chat.cpp
)
target_include_directories(test_default_room_chat PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_default_room_chat PRIVATE
    backend_lib
)
add_test(NAME test_default_room_chat COMMAND test_default_room_chat)
