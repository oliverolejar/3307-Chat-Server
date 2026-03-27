#include "ClientConnection.h"

ClientConnection::~ClientConnection() {
    if (socket_fd >= 0) {
        close(socket_fd);
    }
}

bool ClientConnection::readPacket(std::string& out) {
    // Check if we already have a complete message in the buffer
    size_t newlinePos = readBuffer_.find('\n');
    if (newlinePos != std::string::npos) {
        out = readBuffer_.substr(0, newlinePos);
        readBuffer_.erase(0, newlinePos + 1);
        return true;
    }

    // Read more data from socket
    char buffer[4096];
    ssize_t bytes = read(socket_fd, buffer, sizeof(buffer) - 1);
    if (bytes <= 0) {
        disconnect();
        return false;
    }

    buffer[bytes] = '\0';
    readBuffer_ += buffer;

    // Try to extract a complete message
    newlinePos = readBuffer_.find('\n');
    if (newlinePos != std::string::npos) {
        out = readBuffer_.substr(0, newlinePos);
        readBuffer_.erase(0, newlinePos + 1);
        return true;
    }

    // No complete message yet, need to read more
    return readPacket(out);
}

void ClientConnection::sendPacket(Packet& packet) {
    std::string packet_data = packet.serialize() + "\n";
    write(socket_fd, packet_data.c_str(), packet_data.size());
}