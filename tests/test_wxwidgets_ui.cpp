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

void EXPECT_FALSE(bool condition, const std::string& msg = "") {
    if (condition) {
        throw std::runtime_error("Expected FALSE but got TRUE. " + msg);
    }
}

TEST(LoginRejectsEmptyServerAddress) {
    ClientCore core;
    bool ok = core.connect("", 8080, "UserA", 1);
    EXPECT_FALSE(ok);
}

TEST(LoginRejectsInvalidPort) {
    ClientCore core;
    bool ok = core.connect("localhost", 70000, "UserA", 1);
    EXPECT_FALSE(ok);
}

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "User Story #5: wxWidgets Desktop UI" << std::endl;
    std::cout << "========================================\n" << std::endl;

    RUN_TEST(LoginRejectsEmptyServerAddress);
    RUN_TEST(LoginRejectsInvalidPort);

    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Results: " << tests_passed << " passed, " << tests_failed << " failed" << std::endl;
    std::cout << "========================================\n" << std::endl;

    return tests_failed > 0 ? 1 : 0;
}
