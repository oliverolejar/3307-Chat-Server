#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cassert>
#include <thread>
#include <chrono>
#include <atomic>
#include <mutex>

#include "../backend/src/ServerState.h"
#include "../backend/src/ClientConnection.h"
#include "../backend/src/ChatMessage.h"

static int tests_passed = 0;
static int tests_failed = 0;

#define TEST(name) void name()
#define RUN_TEST(name) run_test(#name, name)

void run_test(const char* name, void (*test_func)()) {
    std::cout << "Running: " << name << "... ";
    try {
        test_func();
        std::cout << "PASSED" << std::endl;
        tests_passed++;
    } catch (const std::exception& e) {
        std::cout << "FAILED: " << e.what() << std::endl;
        tests_failed++;
    } catch (...) {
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

void EXPECT_EQ(const std::string& actual, const std::string& expected, const std::string& msg = "") {
    if (actual != expected) {
        throw std::runtime_error("Expected '" + expected + "' but got '" + actual + "'. " + msg);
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
    bool isConnected;

    MockClientConnection() : ClientConnection(-1), isConnected(true) {}

    void sendPacket(Packet& packet) override {
        std::lock_guard<std::mutex> lock(messageMutex);
        if (isConnected) {
            receivedMessages.push_back(packet.serialize());
        }
    }

    size_t getReceivedCount() {
        std::lock_guard<std::mutex> lock(messageMutex);
        return receivedMessages.size();
    }

    std::string getReceivedMessage(size_t index) {
        std::lock_guard<std::mutex> lock(messageMutex);
        if (index < receivedMessages.size()) {
            return receivedMessages[index];
        }
        return "";
    }

    void clearMessages() {
        std::lock_guard<std::mutex> lock(messageMutex);
        receivedMessages.clear();
    }

    void disconnect() override {
        isConnected = false;
    }
};

TEST(UserJoinsOnConnection) {
    ServerState server;
    auto client = std::make_shared<MockClientConnection>();

    auto result = server.addClient("Alice", client);

    EXPECT_TRUE(result.success, "User should successfully join");
    EXPECT_TRUE(client->authenticated, "User should be authenticated after joining");
}

TEST(UserCanBeRetrievedAfterJoining) {
    ServerState server;
    auto client = std::make_shared<MockClientConnection>();

    server.addClient("Bob", client);

    auto retrieved = server.getClient("Bob");
    EXPECT_TRUE(retrieved != nullptr, "User should be retrievable after joining");
    EXPECT_TRUE(retrieved == client, "Retrieved client should match original");
}

TEST(MultipleUsersJoinSameRoom) {
    ServerState server;
    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();
    auto client3 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);
    server.addClient("Charlie", client3);

    EXPECT_EQ(server.getClientCount(), 3, "All users should be in the room");

    EXPECT_TRUE(client1->authenticated);
    EXPECT_TRUE(client2->authenticated);
    EXPECT_TRUE(client3->authenticated);
}

TEST(UserUsernameSetCorrectly) {
    ServerState server;
    auto client = std::make_shared<MockClientConnection>();

    server.addClient("TestUser", client);

    EXPECT_EQ(client->username, "TestUser", "Username should be set on client");
}

TEST(NewUserCanJoinAfterOthers) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();
    server.addClient("User1", client1);
    server.addClient("User2", client2);

    auto client3 = std::make_shared<MockClientConnection>();
    auto result = server.addClient("NewUser", client3);

    EXPECT_TRUE(result.success, "New user should be able to join");
    EXPECT_EQ(server.getClientCount(), 3);
}

TEST(MessageBroadcastToAllUsers) {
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

    EXPECT_EQ(client1->getReceivedCount(), 1, "Alice should receive message");
    EXPECT_EQ(client2->getReceivedCount(), 1, "Bob should receive message");
    EXPECT_EQ(client3->getReceivedCount(), 1, "Charlie should receive message");
}

TEST(MessageContainsSenderInfo) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    ChatMessage msg("Alice", "Test message");
    Packet packet("message", msg.toJson());
    server.broadcast(packet);

    std::string received = client2->getReceivedMessage(0);
    EXPECT_TRUE(received.find("Alice") != std::string::npos, "Message should contain sender name");
}

TEST(MessageContainsContent) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    ChatMessage msg("Alice", "This is the message content");
    Packet packet("message", msg.toJson());
    server.broadcast(packet);

    std::string received = client2->getReceivedMessage(0);
    EXPECT_TRUE(received.find("This is the message content") != std::string::npos,
                "Message should contain content");
}

TEST(MessageContainsTimestamp) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    ChatMessage msg("Alice", "Test", "2024-01-15 10:30:00");
    Packet packet("message", msg.toJson());
    server.broadcast(packet);

    std::string received = client2->getReceivedMessage(0);
    EXPECT_TRUE(received.find("2024-01-15") != std::string::npos,
                "Message should contain timestamp");
}

TEST(MultipleBroadcastsAllReceived) {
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

    EXPECT_EQ(client1->getReceivedCount(), 5, "Alice should receive all 5 messages");
    EXPECT_EQ(client2->getReceivedCount(), 5, "Bob should receive all 5 messages");
}

TEST(DifferentSendersBroadcast) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();
    auto client3 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);
    server.addClient("Charlie", client3);

    ChatMessage msg1("Alice", "Hello from Alice");
    Packet packet1("message", msg1.toJson());
    server.broadcast(packet1);

    ChatMessage msg2("Bob", "Hello from Bob");
    Packet packet2("message", msg2.toJson());
    server.broadcast(packet2);

    EXPECT_EQ(client1->getReceivedCount(), 2);
    EXPECT_EQ(client2->getReceivedCount(), 2);
    EXPECT_EQ(client3->getReceivedCount(), 2);
}

TEST(OnlyAuthenticatedUsersReceiveBroadcast) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    EXPECT_TRUE(client1->authenticated);
    EXPECT_TRUE(client2->authenticated);

    ChatMessage msg("Alice", "Test");
    Packet packet("message", msg.toJson());
    server.broadcast(packet);

    EXPECT_EQ(client1->getReceivedCount(), 1);
    EXPECT_EQ(client2->getReceivedCount(), 1);
}

TEST(NewUserReceivesBroadcastsAfterJoining) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    ChatMessage msg1("Alice", "Message 1");
    Packet packet1("message", msg1.toJson());
    server.broadcast(packet1);

    auto client3 = std::make_shared<MockClientConnection>();
    server.addClient("Charlie", client3);

    EXPECT_EQ(client3->getReceivedCount(), 0, "New user shouldn't receive old messages");

    ChatMessage msg2("Bob", "Message 2");
    Packet packet2("message", msg2.toJson());
    server.broadcast(packet2);

    EXPECT_EQ(client3->getReceivedCount(), 1, "New user should receive new messages");
}

TEST(ConversationContinuesAfterUserLeaves) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();
    auto client3 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);
    server.addClient("Charlie", client3);

    server.removeClient("Charlie");

    ChatMessage msg("Alice", "Hello after Charlie left");
    Packet packet("message", msg.toJson());
    server.broadcast(packet);

    EXPECT_EQ(client1->getReceivedCount(), 1);
    EXPECT_EQ(client2->getReceivedCount(), 1);
}

TEST(RejoiningUserReceivesNewMessages) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    server.addClient("Alice", client1);

    ChatMessage msg1("System", "Message 1");
    Packet packet1("message", msg1.toJson());
    server.broadcast(packet1);

    server.removeClient("Alice");

    auto client2 = std::make_shared<MockClientConnection>();
    server.addClient("Alice", client2);

    ChatMessage msg2("System", "Message 2");
    Packet packet2("message", msg2.toJson());
    server.broadcast(packet2);

    EXPECT_EQ(client2->getReceivedCount(), 1, "Rejoined user should receive new messages");
}

TEST(MessageOrderPreserved) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    auto client2 = std::make_shared<MockClientConnection>();

    server.addClient("Alice", client1);
    server.addClient("Bob", client2);

    for (int i = 0; i < 10; i++) {
        ChatMessage msg("Alice", "Message-" + std::to_string(i));
        Packet packet("message", msg.toJson());
        server.broadcast(packet);
    }

    for (size_t i = 0; i < 10; i++) {
        std::string received = client2->getReceivedMessage(i);
        std::string expected = "Message-" + std::to_string(i);
        EXPECT_TRUE(received.find(expected) != std::string::npos,
                    "Message " + std::to_string(i) + " should be in correct order");
    }
}

TEST(RoomStateConsistent) {
    ServerState server;

    auto client1 = std::make_shared<MockClientConnection>();
    server.addClient("User1", client1);
    EXPECT_EQ(server.getClientCount(), 1);

    auto client2 = std::make_shared<MockClientConnection>();
    server.addClient("User2", client2);
    EXPECT_EQ(server.getClientCount(), 2);

    server.removeClient("User1");
    EXPECT_EQ(server.getClientCount(), 1);

    auto client3 = std::make_shared<MockClientConnection>();
    server.addClient("User3", client3);
    EXPECT_EQ(server.getClientCount(), 2);

    ChatMessage msg("User2", "Test");
    Packet packet("message", msg.toJson());
    server.broadcast(packet);

    EXPECT_EQ(client2->getReceivedCount(), 1);
    EXPECT_EQ(client3->getReceivedCount(), 1);
}

TEST(ChatMessageRoomIDDefault) {
    ChatMessage msg("Alice", "Hello");

    EXPECT_TRUE(msg.roomID.empty(), "Default roomID should be empty for default room");
}

TEST(ChatMessageWithExplicitRoomID) {
    ChatMessage msg("Alice", "general", "Hello room!", "2024-01-01 12:00:00");

    EXPECT_EQ(msg.roomID, "general", "RoomID should be set");
    EXPECT_EQ(msg.sender, "Alice");
    EXPECT_EQ(msg.content, "Hello room!");
}

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "User Story #3: Default Room-Based Chat Tests" << std::endl;
    std::cout << "========================================\n" << std::endl;

    std::cout << "\n--- User automatically joins default room ---\n" << std::endl;
    RUN_TEST(UserJoinsOnConnection);
    RUN_TEST(UserCanBeRetrievedAfterJoining);
    RUN_TEST(MultipleUsersJoinSameRoom);
    RUN_TEST(UserUsernameSetCorrectly);
    RUN_TEST(NewUserCanJoinAfterOthers);

    std::cout << "\n--- Messages broadcast to all users in room ---\n" << std::endl;
    RUN_TEST(MessageBroadcastToAllUsers);
    RUN_TEST(MessageContainsSenderInfo);
    RUN_TEST(MessageContainsContent);
    RUN_TEST(MessageContainsTimestamp);
    RUN_TEST(MultipleBroadcastsAllReceived);
    RUN_TEST(DifferentSendersBroadcast);
    RUN_TEST(OnlyAuthenticatedUsersReceiveBroadcast);

    std::cout << "\n--- New users see ongoing conversation ---\n" << std::endl;
    RUN_TEST(NewUserReceivesBroadcastsAfterJoining);
    RUN_TEST(ConversationContinuesAfterUserLeaves);
    RUN_TEST(RejoiningUserReceivesNewMessages);
    RUN_TEST(MessageOrderPreserved);
    RUN_TEST(RoomStateConsistent);
    RUN_TEST(ChatMessageRoomIDDefault);
    RUN_TEST(ChatMessageWithExplicitRoomID);

    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Results: " << tests_passed << " passed, " << tests_failed << " failed" << std::endl;
    std::cout << "========================================\n" << std::endl;

    return tests_failed > 0 ? 1 : 0;
}
