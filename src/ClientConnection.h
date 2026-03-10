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

    ClientConnection(int fd) {
        socket_fd = fd;
    }
    ~ClientConnection();

    bool readPacket(std::string& out);
    void sendPacket(Packet& packet) {};
    void disconnect() {
        close(socket_fd);
    }
};

#endif // CLIENT_CONNECTION_H
