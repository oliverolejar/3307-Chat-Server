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

# User Story 4: Reliable Message Delivery
add_executable(test_reliable_message_delivery
    tests/test_reliable_message_delivery.cpp
)
target_include_directories(test_reliable_message_delivery PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_reliable_message_delivery PRIVATE
    backend_lib
    nlohmann_json::nlohmann_json
)
add_test(NAME test_reliable_message_delivery COMMAND test_reliable_message_delivery)

# User Story 5: wxWidgets Desktop UI (validation)
add_executable(test_wxwidgets_ui
    tests/test_wxwidgets_ui.cpp
    backend/src/ClientCore.cpp
    backend/src/EventQueue.cpp
)
target_include_directories(test_wxwidgets_ui PRIVATE
    ${CMAKE_SOURCE_DIR}/frontend
    ${CMAKE_SOURCE_DIR}/backend/src
    ${asio_SOURCE_DIR}/asio/include
)
target_compile_definitions(test_wxwidgets_ui PRIVATE ASIO_STANDALONE)
target_link_libraries(test_wxwidgets_ui PRIVATE
    backend_lib
    nlohmann_json::nlohmann_json
    Threads::Threads
)
add_test(NAME test_wxwidgets_ui COMMAND test_wxwidgets_ui)

# User Story 6: Basic Error Handling
add_executable(test_basic_error_handling
    tests/test_basic_error_handling.cpp
    backend/src/ClientCore.cpp
    backend/src/EventQueue.cpp
)
target_include_directories(test_basic_error_handling PRIVATE
    ${CMAKE_SOURCE_DIR}/frontend
    ${CMAKE_SOURCE_DIR}/backend/src
    ${asio_SOURCE_DIR}/asio/include
)
target_compile_definitions(test_basic_error_handling PRIVATE ASIO_STANDALONE)
target_link_libraries(test_basic_error_handling PRIVATE
    backend_lib
    nlohmann_json::nlohmann_json
    Threads::Threads
)
add_test(NAME test_basic_error_handling COMMAND test_basic_error_handling)

# User Story 7: Multiple Rooms
add_executable(test_multiple_rooms
    tests/test_multiple_rooms.cpp
)
target_include_directories(test_multiple_rooms PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_multiple_rooms PRIVATE
    backend_lib
    nlohmann_json::nlohmann_json
)
add_test(NAME test_multiple_rooms COMMAND test_multiple_rooms)

# User Story 8: Direct Messages
add_executable(test_direct_messages
    tests/test_direct_messages.cpp
)
target_include_directories(test_direct_messages PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_direct_messages PRIVATE
    backend_lib
    nlohmann_json::nlohmann_json
)
add_test(NAME test_direct_messages COMMAND test_direct_messages)

# User Story 9: Online User List
add_executable(test_online_user_list
    tests/test_online_user_list.cpp
)
target_include_directories(test_online_user_list PRIVATE
    ${CMAKE_SOURCE_DIR}/backend/src
)
target_link_libraries(test_online_user_list PRIVATE
    backend_lib
    nlohmann_json::nlohmann_json
)
add_test(NAME test_online_user_list COMMAND test_online_user_list)
