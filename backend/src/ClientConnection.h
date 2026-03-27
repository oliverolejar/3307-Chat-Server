#ifndef CLIENT_CONNECTION_H
#define CLIENT_CONNECTION_H

#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "Packet.h"

class ClientConnection {
public:
    std::string username;
    bool authenticated = false;
    int socket_fd;

    ClientConnection(int fd) : socket_fd(fd) {}
    virtual ~ClientConnection();

    bool readPacket(std::string& out);
    virtual void sendPacket(Packet& packet);
    virtual void disconnect() {
        if (socket_fd >= 0) {
            close(socket_fd);
        }
    }

private:
    std::string readBuffer_;
};

#endif
