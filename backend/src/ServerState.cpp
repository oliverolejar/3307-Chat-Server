/**
 * @file ServerState.cpp
 * @brief Implements the ServerState class for managing users, rooms, and message routing.
 *
 * This file contains the implementation of ServerState, including
 * user registration, room management, broadcasting logic,
 * and synchronized access to shared server data structures.
 *
 * @author Gian Repaso, Arjun Krishnatry
 */

#include "ServerState.h"

#include <vector>

/// Built-in rooms that cannot be deleted.
static const std::unordered_set<std::string> BUILTIN_ROOMS = {"General", "Random", "Help"};

ServerState::ServerState() : rooms_({"General", "Random", "Help"}) {}

UserManager::ValidationResult ServerState::addClient(
    const std::string &username,
    const std::shared_ptr<ClientConnection> &conn)
{
    if (!conn)
    {
        return {false, "Invalid client connection"};
    }

    UserManager::ValidationResult result = userManager_.registerUser(username);
    if (!result.success)
    {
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

void ServerState::removeClient(const std::string &username)
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        clients_.erase(username);
    }

    userManager_.removeUser(username);
}

void ServerState::broadcast(const Packet &packet)
{
    std::vector<std::shared_ptr<ClientConnection>> snapshot;

    // Check if this is a room-scoped message
    std::string roomID;
    if (packet.type == "message" && packet.payload.contains("roomID"))
    {
        roomID = packet.payload["roomID"].get<std::string>();
    }

    {
        std::lock_guard<std::mutex> lock(mutex_);
        snapshot.reserve(clients_.size());

        for (const auto &pair : clients_)
        {
            if (pair.second && pair.second->authenticated)
            {
                // Room filtering: only filter if BOTH message has roomID AND client has a room set
                bool roomMatch = roomID.empty() ||
                                 pair.second->currentRoom.empty() ||
                                 pair.second->currentRoom == roomID;
                if (roomMatch)
                {
                    snapshot.push_back(pair.second);
                }
            }
        }
    }

    for (const auto &client : snapshot)
    {
        Packet copy = packet;
        client->sendPacket(copy);
    }
}

void ServerState::broadcastToRoom(const Packet &packet, const std::string &roomID)
{
    std::vector<std::shared_ptr<ClientConnection>> snapshot;

    {
        std::lock_guard<std::mutex> lock(mutex_);
        snapshot.reserve(clients_.size());

        for (const auto &pair : clients_)
        {
            if (pair.second && pair.second->authenticated &&
                pair.second->currentRoom == roomID)
            {
                snapshot.push_back(pair.second);
            }
        }
    }

    for (const auto &client : snapshot)
    {
        Packet copy = packet;
        client->sendPacket(copy);
    }
}

void ServerState::broadcastOnlineUsers()
{
    std::vector<std::string> users;

    {
        std::lock_guard<std::mutex> lock(mutex_);
        users.reserve(clients_.size());

        for (const auto &pair : clients_)
        {
            users.push_back(pair.first);
        }
    }

    Packet p("online users", {{"users", users}});
    broadcast(p);
}

bool ServerState::addRoom(const std::string &roomID)
{
    std::lock_guard<std::mutex> lock(mutex_);
    return rooms_.insert(roomID).second;
}

bool ServerState::removeRoom(const std::string &roomID)
{
    if (BUILTIN_ROOMS.count(roomID))
        return false;
    std::lock_guard<std::mutex> lock(mutex_);
    return rooms_.erase(roomID) > 0;
}

std::vector<std::string> ServerState::getRoomList() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return std::vector<std::string>(rooms_.begin(), rooms_.end());
}

void ServerState::moveClientsFromRoom(const std::string &from, const std::string &to)
{
    std::vector<std::shared_ptr<ClientConnection>> snapshot;

    {
        std::lock_guard<std::mutex> lock(mutex_);
        for (const auto &pair : clients_)
        {
            if (pair.second && pair.second->currentRoom == from)
                snapshot.push_back(pair.second);
        }
    }

    for (const auto &c : snapshot)
    {
        c->currentRoom = to;
        Packet p("room_switched", {{"roomID", to}, {"reason", "Room was deleted"}});
        c->sendPacket(p);
    }
}

std::shared_ptr<ClientConnection> ServerState::getClient(const std::string &username) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = clients_.find(username);
    if (it != clients_.end())
    {
        return it->second;
    }
    return nullptr;
}

size_t ServerState::getClientCount() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return clients_.size();
}