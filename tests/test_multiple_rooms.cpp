#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>

#include "../backend/src/ServerState.h"
#include "../backend/src/ClientConnection.h"
#include "../backend/src/ChatMessage.h"
#include "../backend/src/Packet.h"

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

TEST(MessagesStayWithinRoom) {
    ServerState state;
    auto a = std::make_shared<MockClientConnection>();
    auto b = std::make_shared<MockClientConnection>();
    auto c = std::make_shared<MockClientConnection>();
    state.addClient("Alice", a);
    state.addClient("Bob", b);
    state.addClient("Carol", c);

    a->currentRoom = "room1";
    b->currentRoom = "room1";
    c->currentRoom = "room2";

    ChatMessage msg("Alice", "room1", "Room scoped", ChatMessage::getCurrentTimestamp());
    Packet p("message", msg.toJson());
    state.broadcast(p);

    EXPECT_EQ(a->received.size(), 1);
    EXPECT_EQ(b->received.size(), 1);
    EXPECT_EQ(c->received.size(), 0); // expected isolation
}

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "User Story #7: Multiple Rooms" << std::endl;
    std::cout << "========================================\n" << std::endl;

    RUN_TEST(MessagesStayWithinRoom);

    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Results: " << tests_passed << " passed, " << tests_failed << " failed" << std::endl;
    std::cout << "========================================\n" << std::endl;

    return tests_failed > 0 ? 1 : 0;
}
