cmake_minimum_required(VERSION 3.16)
project(chat_application VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch nlohmann/json for ChatMessage toJson/fromJson support
include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(nlohmann_json)

# Source library for backend components
add_library(backend_lib STATIC
    backend/src/UserManager.cpp
    backend/src/ServerState.cpp
    backend/src/ClientConnection.cpp
)
target_include_directories(backend_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(backend_lib PUBLIC
    nlohmann_json::nlohmann_json
)

# Enable testing
enable_testing()

# ============================================================================
# Pure C++ Tests for User Stories
# ============================================================================

# Test executable for User Story #1: Multi-Client Server
add_executable(test_multi_client_server
    tests/test_multi_client_server.cpp
)
target_include_directories(test_multi_client_server PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_multi_client_server PRIVATE
    backend_lib
    nlohmann_json::nlohmann_json
)
add_test(NAME MultiClientServerTests COMMAND test_multi_client_server)

# Test executable for User Story #2: User Login / Identity
add_executable(test_user_identity
    tests/test_user_identity.cpp
)
target_include_directories(test_user_identity PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_user_identity PRIVATE
    backend_lib
    nlohmann_json::nlohmann_json
)
add_test(NAME UserIdentityTests COMMAND test_user_identity)

# Test executable for User Story #3: Default Room-Based Chat
add_executable(test_default_room_chat
    tests/test_default_room_chat.cpp
)
target_include_directories(test_default_room_chat PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_default_room_chat PRIVATE
    backend_lib
    nlohmann_json::nlohmann_json
)
add_test(NAME DefaultRoomChatTests COMMAND test_default_room_chat)
