#ifndef SERVER_STATE_H
#define SERVER_STATE_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <mutex>

#include "UserManager.h"
#include "ClientConnection.h"
#include "Packet.h"

class ServerState {
public:
    ServerState();

    UserManager::ValidationResult addClient(
        const std::string& username,
        const std::shared_ptr<ClientConnection>& conn
    );

    void removeClient(const std::string& username);
    void broadcast(const Packet& packet);
    void broadcastToRoom(const Packet& packet, const std::string& roomID);
    void broadcastOnlineUsers();

    bool addRoom(const std::string& roomID);
    bool removeRoom(const std::string& roomID);
    std::vector<std::string> getRoomList() const;
    void moveClientsFromRoom(const std::string& fromRoom, const std::string& toRoom);

    std::shared_ptr<ClientConnection> getClient(const std::string& username) const;
    size_t getClientCount() const;

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, std::shared_ptr<ClientConnection>> clients_;
    std::unordered_set<std::string> rooms_;
    UserManager userManager_;
};

#endif