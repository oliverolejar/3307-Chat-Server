#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "../backend/src/ChatMessage.h"
#include "../backend/src/Packet.h"
#include "../backend/src/ServerState.h"
#include "../backend/src/ClientConnection.h"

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
    std::vector<std::string> received;
    MockClientConnection() : ClientConnection(-1) {}
    void sendPacket(Packet& packet) override { received.push_back(packet.serialize()); }
};

TEST(ReliableMessageSerialization) {
    ChatMessage msg("Alice", "room1", "Hello", ChatMessage::getCurrentTimestamp());
    Packet p("message", msg.toJson());
    std::string serialized = p.serialize();

    Packet decoded = Packet::deserialize(serialized);
    EXPECT_EQ(decoded.type, "message");
    EXPECT_EQ(decoded.payload.value("sender", ""), "Alice");
    EXPECT_EQ(decoded.payload.value("content", ""), "Hello");
    EXPECT_TRUE(!decoded.payload.value("timestamp", "").empty(), "Timestamp should be present");
}

TEST(ServerRebroadcastPreservesSenderAndTimestamp) {
    ServerState state;
    auto a = std::make_shared<MockClientConnection>();
    auto b = std::make_shared<MockClientConnection>();

    state.addClient("Alice", a);
    state.addClient("Bob", b);

    ChatMessage msg("Alice", "room1", "Hi there", "2024-01-01 12:00:00");
    Packet p("message", msg.toJson());
    state.broadcast(p);

    EXPECT_EQ(a->received.size(), 1u);
    EXPECT_EQ(b->received.size(), 1u);

    Packet decoded = Packet::deserialize(b->received[0]);
    EXPECT_EQ(decoded.payload.value("sender", ""), "Alice");
    EXPECT_EQ(decoded.payload.value("content", ""), "Hi there");
    EXPECT_EQ(decoded.payload.value("timestamp", ""), "2024-01-01 12:00:00");
}

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "User Story #4: Reliable Message Delivery" << std::endl;
    std::cout << "========================================\n" << std::endl;

    RUN_TEST(ReliableMessageSerialization);
    RUN_TEST(ServerRebroadcastPreservesSenderAndTimestamp);

    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Results: " << tests_passed << " passed, " << tests_failed << " failed" << std::endl;
    std::cout << "========================================\n" << std::endl;

    return tests_failed > 0 ? 1 : 0;
}
