#ifndef CLIENT_CONNECTION_H
#define CLIENT_CONNECTION_H

#include <string>
#include <cstring>
#include <cerrno>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "Packet.h"

class ClientConnection {
public:
    std::string username;
    bool authenticated = false;
    std::string currentRoom = "";
    int socket_fd;

    explicit ClientConnection(int fd) : socket_fd(fd) {}
    virtual ~ClientConnection();

    bool readPacket(std::string& out, std::string* errorMessage = nullptr);
    virtual void sendPacket(Packet& packet);
    bool trySendPacket(const Packet& packet, std::string* errorMessage = nullptr);

    virtual void disconnect() {
        if (socket_fd >= 0) {
            close(socket_fd);
            socket_fd = -1;
        }
    }

    bool isConnected() const {
        return socket_fd >= 0;
    }

private:
    std::string readBuffer_;
};

#endif
