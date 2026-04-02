#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>

#include "../backend/src/ServerState.h"
#include "../backend/src/ClientConnection.h"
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

TEST(UserListUpdatesOnJoinAndLeave) {
    ServerState state;
    auto a = std::make_shared<MockClientConnection>();
    auto b = std::make_shared<MockClientConnection>();
    state.addClient("Alice", a);
    state.addClient("Bob", b);

    state.broadcastOnlineUsers();
    EXPECT_EQ(a->received.size(), 1);

    auto decoded = Packet::deserialize(a->received[0]);
    auto users = decoded.payload["users"].get<std::vector<std::string>>();
    EXPECT_EQ(users.size(), 2u);

    // Clear and remove one user, then rebroadcast
    a->received.clear();
    b->received.clear();
    state.removeClient("Bob");
    state.broadcastOnlineUsers();

    EXPECT_EQ(a->received.size(), 1);
    auto decoded2 = Packet::deserialize(a->received[0]);
    auto users2 = decoded2.payload["users"].get<std::vector<std::string>>();
    EXPECT_EQ(users2.size(), 1u);
}

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "User Story #9: Online User List" << std::endl;
    std::cout << "========================================\n" << std::endl;

    RUN_TEST(UserListUpdatesOnJoinAndLeave);

    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Results: " << tests_passed << " passed, " << tests_failed << " failed" << std::endl;
    std::cout << "========================================\n" << std::endl;

    return tests_failed > 0 ? 1 : 0;
}
