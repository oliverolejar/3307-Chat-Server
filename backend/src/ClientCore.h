#ifndef CLIENT_CORE_H
#define CLIENT_CORE_H

#include <asio.hpp>
#include <thread>
#include <string>
#include "EventQueue.h"
#include "Packet.h"

class ClientCore {
    
public:
    ClientCore();
    ~ClientCore();

    void connect(std::string address, int port, std::string username);
    void disconnect();
    void sendMessage(std::string content, std::string roomID);
    EventQueue& getEventQueue();
    void start();
    void stop();

private:
    void readLoop();

    asio::io_context ioContext;
    asio::ip::tcp::socket socket;
    std::thread networkThread;
    EventQueue eventQueue;
    std::string username;
    bool connected;
};

#endif
