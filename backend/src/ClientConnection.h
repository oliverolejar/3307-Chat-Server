/**
 * @file ClientConnection.h
 * @brief Declares the ClientConnection class used for managing a single client connection.
 * 
 * ClientConnection represents a connected client on the server side.
 * It stores authentication state, username, the client's current room,
 * and provides functions for reading and sending Packet objects
 * over a TCP socket. It also maintains an internal read buffer
 * to support partial message reads and ensures safe disconnection
 * and cleanup.
 * 
 * @authors Arjun Krishnatry, Gian Repaso, Gordon Su
 */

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

/**
 * @class ClientConnection
 * @brief Represents a single client's TCP connection on the server.
 * 
 * ClientConnection handles reading and writing Packet objects over a socket.
 * It tracks authentication state, username, and the client's current room.
 * The class also provides safe disconnection and error reporting.
 */
class ClientConnection {
public:
    std::string username;           ///< Username associated with this connection.
    bool authenticated = false;     ///< Whether the client has successfully authenticated.
    std::string currentRoom = "";   ///< The room the client is currently in.
    int socket_fd;                  ///< File descriptor for the client's socket.

    /**
     * @brief Constructs a ClientConnection with an existing socket descriptor.
     * @param fd The socket file descriptor.
     */
    explicit ClientConnection(int fd) : socket_fd(fd) {}

    /**
     * @brief Destructor that ensures the socket is closed.
     */
    virtual ~ClientConnection();

    /**
     * @brief Reads a complete packet from the socket.
     * 
     * This function accumulates data in an internal buffer until a newline character
     * is found, indicating a complete serialized Packet.
     * 
     * @param out The output string containing the serialized packet.
     * @param errorMessage Optional pointer to receive an error message.
     * @return True if a complete packet was read, false otherwise.
     */
    bool readPacket(std::string& out, std::string* errorMessage = nullptr);
    
    /**
     * @brief Sends a packet to the client.
     * 
     * This function wraps trySendPacket() and ignores any error message.
     * 
     * @param packet The packet to send.
     */
    virtual void sendPacket(Packet& packet);
    
    /**
     * @brief Attempts to send a packet to the client.
     * 
     * Serializes the packet and writes it to the socket. If the write fails,
     * the connection is closed and an error message is returned.
     * 
     * @param packet The packet to send.
     * @param errorMessage Optional pointer to receive an error message.
     * @return True if the packet was successfully sent, false otherwise.
     */
    bool trySendPacket(const Packet& packet, std::string* errorMessage = nullptr);

    /**
     * @brief Disconnects the client by closing the socket.
     */
    virtual void disconnect() {
        if (socket_fd >= 0) {
            close(socket_fd);
            socket_fd = -1;
        }
    }

    /**
     * @brief Checks whether the socket is still connected.
     * @return True if the socket file descriptor is valid.
     */
    bool isConnected() const {
        return socket_fd >= 0;
    }

private:
    std::string readBuffer_;    ///< Buffer used to accumulate partial incoming data.
};

#endif
