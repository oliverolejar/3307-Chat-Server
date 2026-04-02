#include <iostream>
#include <stdexcept>
#include <string>

#include "../backend/src/ClientCore.h"
#include "../backend/src/EventQueue.h"
#include "../backend/src/ClientEvent.h"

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

TEST(ConnectionErrorEventOnBadAddress) {
    ClientCore core;
    bool ok = core.connect("bad.host.invalid", 8080, "UserA", 1);
    EXPECT_TRUE(!ok);
    ClientEvent ev = core.getEventQueue().tryPop();
    EXPECT_EQ(ev.type, "error");
}

TEST(ConnectionErrorEventOnBadPort) {
    ClientCore core;
    bool ok = core.connect("localhost", -1, "UserA", 1);
    EXPECT_TRUE(!ok);
    ClientEvent ev = core.getEventQueue().tryPop();
    EXPECT_EQ(ev.type, "error");
}

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "User Story #6: Basic Error Handling" << std::endl;
    std::cout << "========================================\n" << std::endl;

    RUN_TEST(ConnectionErrorEventOnBadAddress);
    RUN_TEST(ConnectionErrorEventOnBadPort);

    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Results: " << tests_passed << " passed, " << tests_failed << " failed" << std::endl;
    std::cout << "========================================\n" << std::endl;

    return tests_failed > 0 ? 1 : 0;
}
