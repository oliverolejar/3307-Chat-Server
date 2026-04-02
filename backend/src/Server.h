/**
 * @file Server.h
 * @brief Declares the Server class responsible for managing client connections and routing messages.
 * 
 * The Server class listens for incoming TCP connections, accepts clients,
 * and delegates message handling to worker threads. It interacts
 * with ServerState to manage connected clients, rooms, and message broadcasting.
 * The server supports both IPv4 and IPv6 (dual-stack) when available.
 * 
 * This class owns the main server loop and ensures proper startup, shutdown,
 * and cleanup of resources.
 * 
 * @author Gian Repaso
 */

#ifndef SERVER_H
#define SERVER_H

#include <atomic>
#include <memory>
#include <thread>
#include <string>
#include <cstdlib>

#include <unistd.h>
#include <cstring>
#include <cerrno>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "ServerState.h"
#include "Packet.h"
#include "ChatMessage.h"

/**
 * @class Server
 * @brief A TCP server that accepts clients and routes chat messages.
 * 
 * The Server class listens on a specified port, accepts incoming client connections,
 * and spawns a thread for each client. It uses ServerState to manage authentication,
 * room membership, and message broadcasting.
 */
class Server {
public:
    /**
     * @brief Constructs a Server bound to a specific port.
     * @param port The port number to listen on.
     */
    explicit Server(int port);

    /**
     * @brief Destructor that stops the server and releases resources.
     */
    ~Server();

    /**
     * @brief Starts the server and begins accepting client connections.
     * 
     * Creates a socket (IPv6 dual-stack when supported), binds to the port,
     * listens for incoming connections, and enters the main accept loop.
     * 
     * @return True if the server started successfully, false otherwise.
     */
    bool start();

    /**
     * @brief Stops the server and closes the listening socket.
     */
    void stop();

private:
    int port_;                  ///< Port number the server listens on.
    int server_fd_;             ///< File descriptor for the listening socket.
    std::atomic<bool> running_; ///< Indicates whether the server is running.
    ServerState serverState_;   ///< Manages clients, rooms, and message routing.

    /**
     * @brief Handles communication with a single connected client.
     * 
     * Reads incoming packets, processes commands (login, message, room actions),
     * and sends appropriate responses. Disconnects the client on error.
     * 
     * @param client Shared pointer to the connected ClientConnection.
     */
    void handleClient(std::shared_ptr<ClientConnection> client);

    /**
     * @brief Sends an error packet to a client.
     * @param client The client to send the error to.
     * @param message The error message to include in the packet.
     */
    void sendError(const std::shared_ptr<ClientConnection>& client, const std::string& message);
};

#endif