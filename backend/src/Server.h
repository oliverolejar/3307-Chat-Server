#ifndef SERVER_H
#define SERVER_H

#include <atomic>
#include <memory>
#include <thread>
#include <string>
#include <cstdlib>

#include <unistd.h>
#include <cstring>
#include <cerrno>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "ServerState.h"
#include "Packet.h"
#include "ChatMessage.h"

class Server {
public:
    explicit Server(int port);
    ~Server();

    bool start();
    void stop();

private:
    int port_;
    int server_fd_;
    std::atomic<bool> running_;
    ServerState serverState_;

    void handleClient(std::shared_ptr<ClientConnection> client);
    void sendError(const std::shared_ptr<ClientConnection>& client, const std::string& message);
};

#endif