# Chat Application

A C++ chat application with client-server architecture.

## Prerequisites

- CMake (version 3.16 or higher)
- C++17 compatible compiler (g++, clang++)
- wxWidgets (version 3.0 or higher)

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
