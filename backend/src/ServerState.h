/**
 * @file ServerState.h
 * @brief Declares the ServerState class responsible for managing users, rooms, and message routing.
 * 
 * ServerState maintains the authoritative state of the server, including
 * connected clients, available chat rooms, and user authentication.
 * It provides thread-safe operations for adding/removing clients,
 * broadcasting messages, and managing room membership. This class
 * is used by the Server to coordinate all shared state across
 * multiple client-handling threads.
 * 
 * @author Gian Repaso, Arjun Krishnatry
 */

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

/**
 * @class ServerState
 * @brief Manages global server state including clients, rooms, and user validation.
 * 
 * ServerState provides synchronized access to shared data structures
 * such as the client list and room list. It handles user registration,
 * room creation and deletion, message broadcasting, and room-based routing.
 */
class ServerState {
public:
    /**
     * @brief Constructs the server state with built-in rooms.
     */
    ServerState();

    /**
     * @brief Registers a new client and authenticates their username.
     * 
     * Validates the username using UserManager, stores the client connection,
     * and marks the client as authenticated.
     * 
     * @param username The username requested by the client.
     * @param conn Shared pointer to the client's connection.
     * @return A ValidationResult indicating success or failure.
     */
    UserManager::ValidationResult addClient(
        const std::string& username,
        const std::shared_ptr<ClientConnection>& conn
    );

    /**
     * @brief Removes a client from the server.
     * @param username The username of the client to remove.
     */
    void removeClient(const std::string& username);

    /**
     * @brief Broadcasts a packet to all authenticated clients.
     * 
     * If the packet is a room-scoped message, only clients in that room
     * will receive it.
     * 
     * @param packet The packet to broadcast.
     */
    void broadcast(const Packet& packet);

    /**
     * @brief Broadcasts a packet to all clients in a specific room.
     * @param packet The packet to send.
     * @param roomID The room to broadcast to.
     */
    void broadcastToRoom(const Packet& packet, const std::string& roomID);

    /**
     * @brief Broadcasts the list of online users to all clients.
     */
    void broadcastOnlineUsers();

     /**
     * @brief Adds a new chat room.
     * @param roomID The room name.
     * @return True if the room was added, false if it already exists.
     */
    bool addRoom(const std::string& roomID);

    /**
     * @brief Removes a chat room.
     * 
     * Built-in rooms cannot be removed.
     * 
     * @param roomID The room to remove.
     * @return True if the room was removed, false otherwise.
     */
    bool removeRoom(const std::string& roomID);

    /**
     * @brief Retrieves a list of all rooms.
     * @return A vector containing all room names.
     */
    std::vector<std::string> getRoomList() const;

    /**
     * @brief Moves all clients from one room to another.
     * 
     * Used when a room is deleted. Clients are notified via a room_switched packet.
     * 
     * @param fromRoom The room being removed.
     * @param toRoom The room clients should be moved to.
     */
    void moveClientsFromRoom(const std::string& fromRoom, const std::string& toRoom);

    /**
     * @brief Retrieves a client connection by username.
     * @param username The username to look up.
     * @return A shared pointer to the client's connection, or nullptr if not found.
     */
    std::shared_ptr<ClientConnection> getClient(const std::string& username) const;
    
    /**
     * @brief Returns the number of connected clients.
     */
    size_t getClientCount() const;

private:
    mutable std::mutex mutex_;  ///< Protects access to shared state.
    std::unordered_map<std::string, std::shared_ptr<ClientConnection>> clients_;    ///< Active clients.
    std::unordered_set<std::string> rooms_; ///< Set of available chat rooms.
    UserManager userManager_;   ///< Handles username validation and uniqueness.
};

#endif