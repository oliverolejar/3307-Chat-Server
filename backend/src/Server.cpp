/**
 * @file Server.cpp
 * @brief Implements the Server class for managing client connections and routing messages.
 * 
 * This file contains the implementation of the Server class,
 * including socket setup, IPv4/IPv6 handling, the main accept loop,
 * and per-client message processing. It delegates room and user management
 * to ServerState.
 * 
 * @author Gian Repaso
 */

#include "Server.h"

#include <iostream>
#include <stdexcept>

Server::Server(int port)
    : port_(port), server_fd_(-1), running_(false) {}

Server::~Server() {
    stop();
}

bool Server::start() {
    if (port_ <= 0 || port_ > 65535) {
        std::cerr << "Invalid port number. Use a port between 1 and 65535.\n";
        return false;
    }

    // Prefer an IPv6 dual-stack socket so the server is reachable from
    // both IPv4 and IPv6 clients across the network. If the platform
    // doesn't support it, fall back to an IPv4-only socket.
    auto createSocket = [](int family) {
        return socket(family, SOCK_STREAM, 0);
    };

    server_fd_ = createSocket(AF_INET6);
    bool usingIPv6 = server_fd_ >= 0;

    if (!usingIPv6) {
        server_fd_ = createSocket(AF_INET);
    }

    if (server_fd_ < 0) {
        std::cerr << "Failed to create server socket: " << std::strerror(errno) << "\n";
        return false;
    }

    int opt = 1;
    if (setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "setsockopt(SO_REUSEADDR) failed: " << std::strerror(errno) << "\n";
        close(server_fd_);
        server_fd_ = -1;
        return false;
    }

#ifdef SO_REUSEPORT
    setsockopt(server_fd_, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));
#endif

    if (usingIPv6) {
        // Allow IPv4-mapped connections too (dual stack) when supported.
        int v6only = 0;
        setsockopt(server_fd_, IPPROTO_IPV6, IPV6_V6ONLY, &v6only, sizeof(v6only));

        sockaddr_in6 server_addr{};
        server_addr.sin6_family = AF_INET6;
        server_addr.sin6_addr = in6addr_any;
        server_addr.sin6_port = htons(port_);

        if (bind(server_fd_, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0) {
            std::cerr << "Bind failed (IPv6): " << std::strerror(errno) << "\n";
            close(server_fd_);
            server_fd_ = -1;
            return false;
        }
    } else {
        sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons(port_);

        if (bind(server_fd_, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0) {
            std::cerr << "Bind failed (IPv4): " << std::strerror(errno) << "\n";
            close(server_fd_);
            server_fd_ = -1;
            return false;
        }
    }

    if (listen(server_fd_, SOMAXCONN) < 0) {
        std::cerr << "Listen failed: " << std::strerror(errno) << "\n";
        close(server_fd_);
        server_fd_ = -1;
        return false;
    }

    running_ = true;
    std::cout << "Server listening on port " << port_ << std::endl;

    while (running_) {
        sockaddr_storage client_addr{};
        socklen_t client_len = sizeof(client_addr);

        int client_fd = accept(server_fd_, reinterpret_cast<sockaddr*>(&client_addr), &client_len);
        if (client_fd < 0) {
            if (running_) {
                std::cerr << "Accept failed: " << std::strerror(errno) << "\n";
            }
            continue;
        }

        auto client = std::make_shared<ClientConnection>(client_fd);
        std::thread(&Server::handleClient, this, client).detach();
    }

    return true;
}

void Server::stop() {
    running_ = false;

    if (server_fd_ >= 0) {
        close(server_fd_);
        server_fd_ = -1;
    }
}

void Server::sendError(const std::shared_ptr<ClientConnection>& client, const std::string& message) {
    if (!client) {
        return;
    }

    Packet errorPacket("error", {{"message", message}});
    std::string ignored;
    client->trySendPacket(errorPacket, &ignored);
}

void Server::handleClient(std::shared_ptr<ClientConnection> client) {
    if (!client) {
        return;
    }

    std::string rawPacket;
    std::string readError;

    while (running_ && client->readPacket(rawPacket, &readError)) {
        try {
            Packet packet = Packet::deserialize(rawPacket);

            if (packet.type == "login") {
                std::string username = packet.payload.value("username", "");

                auto result = serverState_.addClient(username, client);

                Packet response(
                    "login_result",
                    {
                        {"success", result.success},
                        {"error", result.error}
                    }
                );

                std::string sendFailure;
                if (!client->trySendPacket(response, &sendFailure)) {
                    break;
                }

                if (!result.success) {
                    break;
                }

                std::vector<std::string> rooms = serverState_.getRoomList();
                Packet roomListPacket("room_list_update", {{"rooms", rooms}});
                client->trySendPacket(roomListPacket, &sendFailure);

                // Broadcast updated online users list to all clients
                serverState_.broadcastOnlineUsers();
            }
            else if (packet.type == "message") {
                if (!client->authenticated) {
                    sendError(client, "You must log in first");
                    continue;
                }

                // Parse the incoming message
                ChatMessage incomingMsg = ChatMessage::fromJson(packet.payload);

                // Construct outgoing message with authenticated sender and server timestamp
                // This ensures sender identity is verified and timestamp is consistent
                ChatMessage msg(
                    client->username,           // Use authenticated username (security)
                    incomingMsg.roomID,         // Preserve room from client
                    incomingMsg.content,        // Preserve content from client
                    ChatMessage::getCurrentTimestamp()  // Server-authoritative timestamp
                );

                Packet outgoing("message", msg.toJson());
                serverState_.broadcastToRoom(outgoing, msg.roomID);
            }
            else if (packet.type == "join_room") {
                std::string roomID = packet.payload.value("roomID", "");
                client->currentRoom = roomID;
            }
            else if (packet.type == "leave_room") {
                client->currentRoom = "";
            }
            else if (packet.type == "create_room") {
                if (!client->authenticated) {
                    sendError(client, "You must log in first");
                    continue;
                }
                std::string roomID = packet.payload.value("roomID", "");
                if (!serverState_.addRoom(roomID)) {
                    sendError(client, "Room already exists");
                    continue;
                }
                std::vector<std::string> rooms = serverState_.getRoomList();
                serverState_.broadcast(Packet("room_list_update", {{"rooms", rooms}}));
            }
            else if (packet.type == "delete_room") {
                if (!client->authenticated) {
                    sendError(client, "You must log in first");
                    continue;
                }
                std::string roomID = packet.payload.value("roomID", "");
                if (!serverState_.removeRoom(roomID)) {
                    sendError(client, "Cannot delete room");
                    continue;
                }
                serverState_.moveClientsFromRoom(roomID, "General");
                std::vector<std::string> rooms = serverState_.getRoomList();
                serverState_.broadcast(Packet("room_list_update", {{"rooms", rooms}}));
            }
            else if (packet.type == "request_online_users") {
                if (!client->authenticated) {
                    sendError(client, "You must log in first");
                    continue;
                }
                serverState_.broadcastOnlineUsers();
            }
            else if (packet.type == "disconnect") {
                break;
            }
            else {
                sendError(client, "Unknown packet type");
            }
        }
        catch (const std::exception& e) {
            sendError(client, std::string("Invalid packet format: ") + e.what());
        }
    }

    if (!readError.empty()) {
        std::cerr << "Client disconnected";
        if (!client->username.empty()) {
            std::cerr << " (" << client->username << ")";
        }
        std::cerr << ": " << readError << std::endl;
    }

    if (client->authenticated) {
        serverState_.removeClient(client->username);
        // Broadcast updated online users list to all clients
        serverState_.broadcastOnlineUsers();
    }

    client->disconnect();
}

int main(int argc, char* argv[]) {
    int port = 8080;
    if (argc > 1) {
        port = std::atoi(argv[1]);
    }

    if (port <= 0 || port > 65535) {
        std::cerr << "Invalid port number. Use a port between 1 and 65535.\n";
        return 1;
    }

    Server server(port);
    if (!server.start()) {
        std::cerr << "Failed to start server\n";
        return 1;
    }

    return 0;
}
