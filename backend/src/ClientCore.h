/**
 * @file ClientCore.h
 * @brief Declares the ClientCore class responsible for managing the client's network connection.
 * 
 * ClientCore handles connecting to the server, sending messages,
 * creating and deleting rooms, and receiving asynchronous events
 * from the server. It uses ASIO for networking and pushes incoming events
 * into an EventQueue for consumption by the UI layer. This class
 * runs a background network thread to process asynchronous reads
 * and ensures thread-safe delivery to the rest of the client application.
 * 
 * @authors Oliver Olejar, Gian Repaso, Arjun Krishnatry
 */

#ifndef CLIENT_CORE_H
#define CLIENT_CORE_H

#include <asio.hpp>
#include <thread>
#include <string>
#include <nlohmann/json.hpp>
#include "EventQueue.h"
#include "Packet.h"

/**
 * @class ClientCore
 * @brief Handles all client-side networking, including sending packets and receiving events.
 * 
 * ClientCore manages the TCP connection to the server, performs login,
 * sends chat messages, and processes incoming packets asynchronously.
 * Events received from the server are pushed into an EventQueue for the UI
 * to consume.
 */
class ClientCore {
public:
    /**
     * @brief Constructs a ClientCore instance with an uninitialized socket.
     */
    ClientCore();

    /**
     * @brief Destructor that stops the network thread and closes the connection.
     */
    ~ClientCore();

    /**
     * @brief Attempts to connect to the server and authenticate the user.
     * 
     * Performs DNS resolution, establishes a TCP connection, sends a login packet,
     * and starts the asynchronous read loop.
     * 
     * @param address Server hostname or IP address.
     * @param port Server port number.
     * @param username Username to authenticate with.
     * @param timeoutSeconds Connection timeout in seconds (default: 5).
     * @return True if the connection and login succeeded, false otherwise.
     */
    bool connect(std::string address, int port, std::string username, int timeoutSeconds = 5);
    
    /**
     * @brief Disconnects from the server and stops the network thread.
     */
    void disconnect();
    
    /**
     * @brief Sends a chat message to the server.
     * @param content The message text.
     * @param roomID The room to send the message to.
     */
    void sendMessage(std::string content, std::string roomID);
    
    /**
     * @brief Requests to join a chat room.
     * @param roomID The room to join.
     */
    void joinRoom(std::string roomID);
    
    /**
     * @brief Requests the server to create a new chat room.
     * @param roomID The name of the room to create.
     */
    void createRoom(const std::string& roomID);
    
    /**
     * @brief Requests the server to delete a chat room.
     * @param roomID The name of the room to delete.
     */
    void deleteRoom(const std::string& roomID);
    
    /**
     * @brief Returns the event queue used to deliver server events to the UI.
     */
    EventQueue& getEventQueue();
    
    /**
     * @brief Starts the asynchronous read loop and network thread.
     */
    void start();
    
    /**
     * @brief Stops the network thread and disconnects from the server.
     */
    void stop();

    /**
     * @brief Checks whether the client is currently connected.
     * @return True if connected, false otherwise.
     */
    bool isConnected() const;
    
    /**
     * @brief Returns the last error message produced by a failed operation.
     */
    std::string getLastError() const;

private:
    /**
     * @brief Begins an asynchronous read loop that processes incoming packets.
     */
    void readLoop();
    
    /**
     * @brief Pushes an event into the event queue.
     * @param type The event type string.
     * @param data JSON payload associated with the event.
     */
    void pushEvent(const std::string& type, const nlohmann::json& data);

    asio::io_context ioContext;     ///< ASIO I/O context for networking.
    asio::ip::tcp::socket socket;   ///< TCP socket used for communication.
    std::thread networkThread;      ///< Background thread running the ASIO event loop.
    EventQueue eventQueue;          ///< Queue of events received from the server.
    std::string username;           ///< Username used for authentication.
    bool connected;                 ///< Whether the client is currently connected.
    std::string lastError;          ///< Stores the most recent error message.
};

#endif
