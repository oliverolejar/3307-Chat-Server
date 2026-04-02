#ifndef SERVER_STATE_H
#define SERVER_STATE_H

#include <string>
#include <unordered_map>
#include <memory>
#include <mutex>

#include "UserManager.h"
#include "ClientConnection.h"
#include "Packet.h"

class ServerState {
public:
    ServerState() = default;

    UserManager::ValidationResult addClient(
        const std::string& username,
        const std::shared_ptr<ClientConnection>& conn
    );

    void removeClient(const std::string& username);
    void broadcast(const Packet& packet);
    void broadcastToRoom(const Packet& packet, const std::string& roomID);
    void broadcastOnlineUsers();

    std::shared_ptr<ClientConnection> getClient(const std::string& username) const;
    size_t getClientCount() const;

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, std::shared_ptr<ClientConnection>> clients_;
    UserManager userManager_;
};

#endif