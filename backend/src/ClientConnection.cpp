/**
 * @file ClientConnection.cpp
 * @brief Implements the ClientConnection class for managing client socket I/O.
 * 
 * This file contains the implementation of ClientConnection, including
 * packet reading, packet sending, error handling, and safe disconnection.
 * 
 * @authors Arjun Krishnatry, Gian Repaso, Gordon Su
 */

#include "ClientConnection.h"

ClientConnection::~ClientConnection() {
    disconnect();
}

bool ClientConnection::readPacket(std::string& out, std::string* errorMessage) {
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

    if (bytes == 0) {
        if (errorMessage) {
            *errorMessage = "Connection closed by peer";
        }
        disconnect();
        return false;
    }

    if (bytes < 0) {
        if (errorMessage) {
            *errorMessage = std::string("Read failed: ") + std::strerror(errno);
        }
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
    std::string ignored;
    trySendPacket(packet, &ignored);
}

bool ClientConnection::trySendPacket(const Packet& packet, std::string* errorMessage) {
    if (socket_fd < 0) {
        if (errorMessage) {
            *errorMessage = "Socket is not connected";
        }
        return false;
    }

    std::string packet_data = packet.serialize() + "\n";
    size_t totalSent = 0;

    while (totalSent < packet_data.size()) {
        ssize_t sent = write(
            socket_fd,
            packet_data.c_str() + totalSent,
            packet_data.size() - totalSent
        );

        if (sent <= 0) {
            if (errorMessage) {
                *errorMessage = std::string("Write failed: ") + std::strerror(errno);
            }
            disconnect();
            return false;
        }

        totalSent += static_cast<size_t>(sent);
    }

    return true;
}