#ifndef SERVER_H
#define SERVER_H

#include <atomic>
#include <memory>
#include <thread>
#include <string>

#include <unistd.h>
#include <cstring>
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
};

#endif // SERVER_H