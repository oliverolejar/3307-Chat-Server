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

After building, run the tests from the build directory:

```bash
ctest
```

Or run individual test executables:

```bash
./test_multi_client_server
./test_user_identity
./test_default_room_chat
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
