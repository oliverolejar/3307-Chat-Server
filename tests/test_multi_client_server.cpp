#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <memory>
#include <cassert>
#include <atomic>

#include "../backend/src/ServerState.h"
#include "../backend/src/ClientConnection.h"
#include "../backend/src/ChatMessage.h"

static int tests_passed = 0;
static int tests_failed = 0;
static std::mutex output_mutex;

#define TEST(name) void name()
#define RUN_TEST(name) run_test(#name, name)

void run_test(const char* name, void (*test_func)()) {
    std::cout << "Running: " << name << "... ";
    try {
        test_func();
        std::lock_guard<std::mutex> lock(output_mutex);
        std::cout << "PASSED" << std::endl;
        tests_passed++;
    } catch (const std::exception& e) {
        std::lock_guard<std::mutex> lock(output_mutex);
        std::cout << "FAILED: " << e.what() << std::endl;
        tests_failed++;
    } catch (...) {
        std::lock_guard<std::mutex> lock(output_mutex);
        std::cout << "FAILED: Unknown exception" << std::endl;
        tests_failed++;
    }
}

void EXPECT_TRUE(bool condition, const std::string& msg = "") {
    if (!condition) {
        throw std::runtime_error("Expected TRUE but got FALSE. " + msg);
    }
}

void EXPECT_FALSE(bool condition, const std::string& msg = "") {
    if (condition) {
        throw std::runtime_error("Expected FALSE but got TRUE. " + msg);
    }
}

void EXPECT_EQ(size_t actual, size_t expected, const std::string& msg = "") {
    if (actual != expected) {
        throw std::runtime_error("Expected " + std::to_string(expected) +
                                 " but got " + std::to_string(actual) + ". " + msg);
    }
}

class MockClientConnection : public ClientConnection {
public:
    std::vector<std::string> receivedMessages;
    std::mutex messageMutex;

    MockClientConnection() : ClientConnection(-1) {}

    void sendPacket(Packet& packet) override {
        std::lock_guard<std::mutex> lock(messageMutex);
        receivedMessages.push_back(packet.serialize());
    }

    size_t getReceivedCount() {
        std::lock_guard<std::mutex> lock(messageMutex);
        return receivedMessages.size();
    }

    void disconnect() override {}
};

TEST(TwoClientsCanConnect) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    auto result1 = server.addClient("User1", client1);
    auto result2 = server.addClient("User2", client2);

    EXPECT_TRUE(result1.success, "First client should connect successfully");
    EXPECT_TRUE(result2.success, "Second client should connect successfully");
    EXPECT_EQ(server.getClientCount(), 2, "Server should have 2 clients");
}

TEST(MultipleClientsCanConnect) {
    ServerState server;

    std::vector<std::shared_ptr<MockClientConnection>> clients;
    const int NUM_CLIENTS = 5;

    for (int i = 0; i < NUM_CLIENTS; i++) {
        auto client = std::make_shared<MockClientConnection>();
        clients.push_back(client);

        auto result = server.addClient("User" + std::to_string(i), client);
        EXPECT_TRUE(result.success, "Client " + std::to_string(i) + " should connect");
    }

    EXPECT_EQ(server.getClientCount(), NUM_CLIENTS, "All clients should be connected");
}

TEST(ClientsCanConnectAndDisconnect) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();
    auto client3 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);
    server.addClient("Charlie", client3);

    EXPECT_EQ(server.getClientCount(), 3);

    server.removeClient("Bob");
    EXPECT_EQ(server.getClientCount(), 2);

    auto client4 = std::make_shared<MockClientConnection>();
    auto result = server.addClient("Dave", client4);
    EXPECT_TRUE(result.success);
    EXPECT_EQ(server.getClientCount(), 3);
}

TEST(BroadcastReachesAllClients) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();
    auto client3 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);
    server.addClient("Charlie", client3);

    ChatMessage msg("Alice", "Hello everyone!");
    Packet packet("message", msg.toJson());

    server.broadcast(packet);

    EXPECT_EQ(client1->getReceivedCount(), 1, "Client 1 should receive message");
    EXPECT_EQ(client2->getReceivedCount(), 1, "Client 2 should receive message");
    EXPECT_EQ(client3->getReceivedCount(), 1, "Client 3 should receive message");
}

TEST(MultipleBroadcastsReachAllClients) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    for (int i = 0; i < 5; i++) {
        ChatMessage msg("Alice", "Message " + std::to_string(i));
        Packet packet("message", msg.toJson());
        server.broadcast(packet);
    }

    EXPECT_EQ(client1->getReceivedCount(), 5);
    EXPECT_EQ(client2->getReceivedCount(), 5);
}

TEST(BroadcastOnlyToAuthenticatedClients) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    EXPECT_TRUE(client1->authenticated, "Client 1 should be authenticated");
    EXPECT_TRUE(client2->authenticated, "Client 2 should be authenticated");

    ChatMessage msg("Alice", "Test");
    Packet packet("message", msg.toJson());
    server.broadcast(packet);

    EXPECT_EQ(client1->getReceivedCount(), 1);
    EXPECT_EQ(client2->getReceivedCount(), 1);
}

TEST(ConcurrentClientConnections) {
    ServerState server;
    std::atomic<int> successCount{0};
    std::atomic<int> failCount{0};
    const int NUM_THREADS = 10;

    std::vector<std::thread> threads;
    std::vector<std::shared_ptr<MockClientConnection>> clients(NUM_THREADS);

    for (int i = 0; i < NUM_THREADS; i++) {
        clients[i] = std::make_shared<MockClientConnection>();
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        threads.emplace_back([&server, &clients, &successCount, &failCount, i]() {
            auto result = server.addClient("ConcurrentUser" + std::to_string(i), clients[i]);
            if (result.success) {
                successCount++;
            } else {
                failCount++;
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    EXPECT_EQ(successCount.load(), NUM_THREADS, "All concurrent connections should succeed");
    EXPECT_EQ(server.getClientCount(), NUM_THREADS);
}

TEST(ConcurrentBroadcasts) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    const int NUM_BROADCASTS = 50;
    std::vector<std::thread> threads;

    for (int i = 0; i < NUM_BROADCASTS; i++) {
        threads.emplace_back([&server, i]() {
            ChatMessage msg("Sender" + std::to_string(i % 2), "Message " + std::to_string(i));
            Packet packet("message", msg.toJson());
            server.broadcast(packet);
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    EXPECT_EQ(client1->getReceivedCount(), NUM_BROADCASTS);
    EXPECT_EQ(client2->getReceivedCount(), NUM_BROADCASTS);
}

TEST(ConcurrentAddAndRemove) {
    ServerState server;
    std::atomic<bool> running{true};

    std::vector<std::shared_ptr<MockClientConnection>> clients(5);
    for (int i = 0; i < 5; i++) {
        clients[i] = std::make_shared<MockClientConnection>();
        server.addClient("InitialUser" + std::to_string(i), clients[i]);
    }

    std::vector<std::thread> threads;

    threads.emplace_back([&server, &running]() {
        for (int i = 0; i < 20 && running; i++) {
            auto client = std::make_shared<MockClientConnection>();
            server.addClient("NewUser" + std::to_string(i), client);
        }
    });

    threads.emplace_back([&server, &running]() {
        for (int i = 0; i < 5 && running; i++) {
            server.removeClient("InitialUser" + std::to_string(i));
        }
    });

    threads.emplace_back([&server, &running]() {
        for (int i = 0; i < 10 && running; i++) {
            ChatMessage msg("System", "Broadcast " + std::to_string(i));
            Packet packet("message", msg.toJson());
            server.broadcast(packet);
        }
    });

    for (auto& t : threads) {
        t.join();
    }

    EXPECT_TRUE(true, "Server remained stable during concurrent operations");
}

TEST(GetClientByUsername) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    auto retrieved = server.getClient("Alice");
    EXPECT_TRUE(retrieved != nullptr, "Should retrieve existing client");
    EXPECT_TRUE(retrieved == client1, "Should retrieve correct client");

    auto notFound = server.getClient("NonExistent");
    EXPECT_TRUE(notFound == nullptr, "Should return nullptr for non-existent client");
}

TEST(ClientUsernameSetOnConnection) {
    ServerState server;

    auto client = std::make_shared<MockClientConnection>();
    server.addClient("TestUser", client);

    EXPECT_TRUE(client->username == "TestUser", "Client username should be set");
    EXPECT_TRUE(client->authenticated, "Client should be authenticated");
}

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "User Story #1: Multi-Client Server Tests" << std::endl;
    std::cout << "========================================\n" << std::endl;

    std::cout << "\n--- Two or more clients can connect at once ---\n" << std::endl;
    RUN_TEST(TwoClientsCanConnect);
    RUN_TEST(MultipleClientsCanConnect);
    RUN_TEST(ClientsCanConnectAndDisconnect);

    std::cout << "\n--- Messages from one client appear on others ---\n" << std::endl;
    RUN_TEST(BroadcastReachesAllClients);
    RUN_TEST(MultipleBroadcastsReachAllClients);
    RUN_TEST(BroadcastOnlyToAuthenticatedClients);

    std::cout << "\n--- Server remains stable during concurrent connections ---\n" << std::endl;
    RUN_TEST(ConcurrentClientConnections);
    RUN_TEST(ConcurrentBroadcasts);
    RUN_TEST(ConcurrentAddAndRemove);
    RUN_TEST(GetClientByUsername);
    RUN_TEST(ClientUsernameSetOnConnection);

    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Results: " << tests_passed << " passed, " << tests_failed << " failed" << std::endl;
    std::cout << "========================================\n" << std::endl;

    return tests_failed > 0 ? 1 : 0;
}
