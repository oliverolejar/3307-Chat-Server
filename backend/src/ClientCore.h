#ifndef CLIENT_CORE_H
#define CLIENT_CORE_H

#include <asio.hpp>
#include <thread>
#include <string>
#include <nlohmann/json.hpp>
#include "EventQueue.h"
#include "Packet.h"

class ClientCore {
public:
    ClientCore();
    ~ClientCore();

    bool connect(std::string address, int port, std::string username, int timeoutSeconds = 5);
    void disconnect();
    void sendMessage(std::string content, std::string roomID);
    void joinRoom(std::string roomID);
    void createRoom(const std::string& roomID);
    void deleteRoom(const std::string& roomID);
    void requestOnlineUsers();
    EventQueue& getEventQueue();
    void start();
    void stop();

    bool isConnected() const;
    std::string getLastError() const;

private:
    void readLoop();
    void pushEvent(const std::string& type, const nlohmann::json& data);

    asio::io_context ioContext;
    asio::ip::tcp::socket socket;
    std::thread networkThread;
    EventQueue eventQueue;
    std::string username;
    bool connected;
    std::string lastError;
};

#endif
