#include "ClientConnection.h"

ClientConnection::~ClientConnection() {
    if (socket_fd >= 0) {
        close(socket_fd);
    }
}

bool ClientConnection::readPacket(std::string& out) {
    char buffer[4096];
    ssize_t bytes = read(socket_fd, buffer, sizeof(buffer) - 1);
    if (bytes <= 0) {
        disconnect();
        return false;
    }

    buffer[bytes] = '\0';
    out = buffer;
    return true;
}

void ClientConnection::sendPacket(Packet& packet) {
    std::string packet_data = packet.serialize() + "\n";
    write(socket_fd, packet_data.c_str(), packet_data.size());
}