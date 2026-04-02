#include "ServerState.h"

#include <vector>

UserManager::ValidationResult ServerState::addClient(
    const std::string& username,
    const std::shared_ptr<ClientConnection>& conn
) {
    if (!conn) {
        return {false, "Invalid client connection"};
    }

    UserManager::ValidationResult result = userManager_.registerUser(username);
    if (!result.success) {
        return result;
    }

    {
        std::lock_guard<std::mutex> lock(mutex_);
        clients_[username] = conn;
    }

    conn->username = username;
    conn->authenticated = true;

    return {true, ""};
}

void ServerState::removeClient(const std::string& username) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        clients_.erase(username);
    }

    userManager_.removeUser(username);
}

void ServerState::broadcast(const Packet& packet) {
    std::vector<std::shared_ptr<ClientConnection>> snapshot;

    {
        std::lock_guard<std::mutex> lock(mutex_);
        snapshot.reserve(clients_.size());

        for (const auto& pair : clients_) {
            if (pair.second && pair.second->authenticated) {
                snapshot.push_back(pair.second);
            }
        }
    }

    for (const auto& client : snapshot) {
        Packet copy = packet;
        client->sendPacket(copy);
    }
}

void ServerState::broadcastToRoom(const Packet& packet, const std::string& roomID) {
    std::vector<std::shared_ptr<ClientConnection>> snapshot;

    {
        std::lock_guard<std::mutex> lock(mutex_);
        snapshot.reserve(clients_.size());

        for (const auto& pair : clients_) {
            if (pair.second && pair.second->authenticated &&
                pair.second->currentRoom == roomID) {
                snapshot.push_back(pair.second);
            }
        }
    }

    for (const auto& client : snapshot) {
        Packet copy = packet;
        client->sendPacket(copy);
    }
}

void ServerState::broadcastOnlineUsers() {
    std::vector<std::string> users;

    {
        std::lock_guard<std::mutex> lock(mutex_);
        users.reserve(clients_.size());

        for (const auto& pair : clients_) {
            users.push_back(pair.first);
        }
    }

    Packet p("online users", {{"users", users}});
    broadcast(p);
}

std::shared_ptr<ClientConnection> ServerState::getClient(const std::string& username) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = clients_.find(username);
    if (it != clients_.end()) {
        return it->second;
    }
    return nullptr;
}

size_t ServerState::getClientCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return clients_.size();
}