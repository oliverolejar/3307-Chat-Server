#include "Server.h"

#include <iostream>
#include <stdexcept>

Server::Server(int port)
    : port_(port), server_fd_(-1), running_(false) {}

Server::~Server() {
    stop();
}

bool Server::start() {
    server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ < 0) {
        std::cerr << "Failed to create server socket\n";
        return false;
    }

    int opt = 1;
    if (setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "setsockopt failed\n";
        close(server_fd_);
        server_fd_ = -1;
        return false;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port_);

    if (bind(server_fd_, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0) {
        std::cerr << "Bind failed\n";
        close(server_fd_);
        server_fd_ = -1;
        return false;
    }

    if (listen(server_fd_, SOMAXCONN) < 0) {
        std::cerr << "Listen failed\n";
        close(server_fd_);
        server_fd_ = -1;
        return false;
    }

    running_ = true;
    std::cout << "Server listening on port " << port_ << std::endl;

    while (running_) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);

        int client_fd = accept(server_fd_, reinterpret_cast<sockaddr*>(&client_addr), &client_len);
        if (client_fd < 0) {
            if (running_) {
                std::cerr << "Accept failed\n";
            }
            continue;
        }

        auto client = std::make_shared<ClientConnection>(client_fd);
        std::thread(&Server::handleClient, this, client).detach();
    }

    return true;
}

void Server::stop() {
    if (running_) {
        running_ = false;
    }

    if (server_fd_ >= 0) {
        close(server_fd_);
        server_fd_ = -1;
    }
}

void Server::handleClient(std::shared_ptr<ClientConnection> client) {
    if (!client) {
        return;
    }

    std::string rawPacket;

    while (running_ && client->readPacket(rawPacket)) {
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

                client->sendPacket(response);

                if (!result.success) {
                    break;
                }
            }
            else if (packet.type == "message") {
                if (!client->authenticated) {
                    Packet errorPacket(
                        "error",
                        {{"message", "You must log in first"}}
                    );
                    client->sendPacket(errorPacket);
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
                serverState_.broadcast(outgoing);
            }
            else if (packet.type == "disconnect") {
                break;
            }
            else {
                Packet errorPacket(
                    "error",
                    {{"message", "Unknown packet type"}}
                );
                client->sendPacket(errorPacket);
            }
        }
        catch (const std::exception&) {
            Packet errorPacket(
                "error",
                {{"message", "Invalid packet format"}}
            );
            client->sendPacket(errorPacket);
        }
    }

    if (client->authenticated) {
        serverState_.removeClient(client->username);
    }

    client->disconnect();
}

int main(int argc, char* argv[]) {
    int port = 8080;
    if (argc > 1) {
        port = std::atoi(argv[1]);
    }

    Server server(port);
    if (!server.start()) {
        std::cerr << "Failed to start server" << std::endl;
        return 1;
    }

    return 0;
}