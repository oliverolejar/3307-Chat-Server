# Chat Application

A C++ chat application with client-server architecture.

## Prerequisites

- CMake (version 3.16 or higher)
- C++17 compatible compiler (g++, clang++)
- wxWidgets (version 3.0 or higher)

### Installing CMake

**macOS (Homebrew):**
```bash
brew install cmake
```

**Ubuntu/Debian:**
```bash
sudo apt-get install cmake
```

### Installing wxWidgets

**macOS (Homebrew):**
```bash
brew install wxwidgets
```

**Ubuntu/Debian:**
```bash
sudo apt-get install libwxgtk3.0-gtk3-dev
```

## Build Instructions

1. Create a build directory and navigate to it:
   ```bash
   mkdir build
   cd build
   ```

2. Generate build files with CMake:
   ```bash
   cmake ..
   ```

3. Build the project:
   ```bash
   make
   ```

## Running Tests

After building, run all tests from the build directory:

```bash
ctest
```

Or with detailed output:

```bash
ctest --output-on-failure
```

### Test Suites

| Test Executable | User Story | Description |
|-----------------|------------|-------------|
| `./test_multi_client_server` | #1 Multi-Client Server | Tests concurrent client connections, message broadcasting, server stability |
| `./test_user_identity` | #2 User Login/Identity | Tests username validation, duplicate rejection, message sender identification |
| `./test_default_room_chat` | #3 Default Room Chat | Tests automatic room joining, message broadcasting to room members |
| `./test_reliable_message_delivery` | #4 Reliable Message Delivery | Tests JSON serialization, timestamp/sender preservation |
| `./test_wxwidgets_ui` | #5 wxWidgets Desktop UI | Tests UI component initialization and event handling |
| `./test_basic_error_handling` | #6 Basic Error Handling | Tests error responses for invalid inputs and connection failures |
| `./test_multiple_rooms` | #7 Multiple Rooms | Tests room isolation (messages stay within their room) |
| `./test_online_user_list` | #9 Online User List | Tests user list updates on join/leave events |

Run individual tests:

```bash
./test_multi_client_server
./test_user_identity
./test_default_room_chat
./test_reliable_message_delivery
./test_wxwidgets_ui
./test_basic_error_handling
./test_multiple_rooms
./test_online_user_list
```

## Running the Application

### Start the Server

From the build directory:

```bash
./chat_server [port]
```

The server defaults to port 8080 if no port is specified.

### Start the Client

From the build directory:

```bash
./chat_client
```

In the login screen, enter the server address, port, and a username, then click Connect.

## Connecting Over Different Networks (ngrok)

If the server and clients are on different WiFi networks, use ngrok to expose the server publicly.

**Server person (one-time setup):**

1. Create a free account at [ngrok.com](https://ngrok.com) and install ngrok.
2. Authenticate:
   ```bash
   ngrok config add-authtoken <your_token>
   ```

**Each session:**

1. Start the chat server as normal.
2. In a second terminal, run:
   ```bash
   ngrok tcp 8080
   ```
3. ngrok will display a forwarding address, e.g.:
   ```
   Forwarding  tcp://0.tcp.ngrok.io:12345 -> localhost:8080
   ```
4. Share `0.tcp.ngrok.io` and `12345` with your teammates — they enter these into the login screen.

**To stop:** press `Ctrl+C` in the ngrok terminal. The tunnel closes immediately and the address becomes unreachable. The address changes each session, so share it fresh each time.
