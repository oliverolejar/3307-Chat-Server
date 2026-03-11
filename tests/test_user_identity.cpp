#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <cassert>
#include <nlohmann/json.hpp>

#include "../backend/src/UserManager.h"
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

void EXPECT_NE_NPOS(size_t pos, const std::string& msg = "") {
    if (pos == std::string::npos) {
        throw std::runtime_error("Expected to find substring. " + msg);
    }
}

TEST(EmptyUsernameRejected) {
    UserManager userManager;
    auto result = userManager.registerUser("");

    EXPECT_FALSE(result.success, "Empty username should be rejected");
    EXPECT_EQ(result.error, "Username is required");
}

TEST(WhitespaceOnlyUsernameRejected) {
    UserManager userManager;
    auto result = userManager.registerUser("   ");

    EXPECT_FALSE(result.success, "Whitespace-only username should be rejected");
    EXPECT_EQ(result.error, "Username cannot be only whitespace");
}

TEST(TabOnlyUsernameRejected) {
    UserManager userManager;
    auto result = userManager.registerUser("\t\t\t");

    EXPECT_FALSE(result.success, "Tab-only username should be rejected");
}

TEST(NewlineOnlyUsernameRejected) {
    UserManager userManager;
    auto result = userManager.registerUser("\n\n");

    EXPECT_FALSE(result.success, "Newline-only username should be rejected");
}

TEST(ValidUsernameAccepted) {
    UserManager userManager;
    auto result = userManager.registerUser("Alice");

    EXPECT_TRUE(result.success, "Valid username should be accepted");
    EXPECT_TRUE(result.error.empty(), "No error message for valid username");
}

TEST(UsernameWithNumbersAccepted) {
    UserManager userManager;
    auto result = userManager.registerUser("User123");

    EXPECT_TRUE(result.success, "Username with numbers should be accepted");
}

TEST(UsernameWithSpecialCharsAccepted) {
    UserManager userManager;
    auto result = userManager.registerUser("user_name-test");

    EXPECT_TRUE(result.success, "Username with special chars should be accepted");
}

TEST(UsernameAtMaxLengthAccepted) {
    UserManager userManager;
    std::string maxUsername(32, 'a');
    auto result = userManager.registerUser(maxUsername);

    EXPECT_TRUE(result.success, "Username at max length should be accepted");
}

TEST(UsernameTooLongRejected) {
    UserManager userManager;
    std::string longUsername(33, 'x');
    auto result = userManager.registerUser(longUsername);

    EXPECT_FALSE(result.success, "Username exceeding max length should be rejected");
    EXPECT_EQ(result.error, "Username must be 32 characters or less");
}

TEST(ValidateUsernameFunction) {
    UserManager userManager;

    auto emptyResult = userManager.validateUsername("");
    EXPECT_FALSE(emptyResult.success, "Empty username validation should fail");

    auto validResult = userManager.validateUsername("ValidUser");
    EXPECT_TRUE(validResult.success, "Valid username validation should pass");
}

TEST(DuplicateUsernameRejected) {
    UserManager userManager;
    userManager.registerUser("Charlie");
    auto result = userManager.registerUser("Charlie");

    EXPECT_FALSE(result.success, "Duplicate username should be rejected");
    EXPECT_EQ(result.error, "Username already taken");
}

TEST(IsUsernameTakenForExistingUser) {
    UserManager userManager;
    userManager.registerUser("Dave");

    EXPECT_TRUE(userManager.isUsernameTaken("Dave"), "Existing username should be taken");
}

TEST(IsUsernameTakenForNonExistingUser) {
    UserManager userManager;

    EXPECT_FALSE(userManager.isUsernameTaken("NonExistent"), "Non-existing username should not be taken");
}

TEST(UsernameAvailableAfterUserLeaves) {
    UserManager userManager;
    userManager.registerUser("Eve");
    userManager.removeUser("Eve");

    auto result = userManager.registerUser("Eve");

    EXPECT_TRUE(result.success, "Username should be available after user leaves");
}

TEST(MultipleUniqueUsersAccepted) {
    UserManager userManager;

    EXPECT_TRUE(userManager.registerUser("User1").success);
    EXPECT_TRUE(userManager.registerUser("User2").success);
    EXPECT_TRUE(userManager.registerUser("User3").success);

    EXPECT_EQ(userManager.getUserCount(), 3, "Should have 3 users");
}

TEST(CaseSensitiveDifferentUsers) {
    UserManager userManager;
    userManager.registerUser("alice");
    auto result = userManager.registerUser("Alice");

    EXPECT_TRUE(result.success, "Different case should be different users");
    EXPECT_EQ(userManager.getUserCount(), 2);
}

TEST(RemoveUserDecreasesCount) {
    UserManager userManager;
    userManager.registerUser("Frank");
    userManager.registerUser("Grace");

    EXPECT_EQ(userManager.getUserCount(), 2);

    userManager.removeUser("Frank");
    EXPECT_EQ(userManager.getUserCount(), 1);

    EXPECT_FALSE(userManager.isUsernameTaken("Frank"), "Removed user should not be taken");
    EXPECT_TRUE(userManager.isUsernameTaken("Grace"), "Remaining user should still be taken");
}

TEST(ConcurrentDuplicateUsernameRejection) {
    UserManager userManager;
    std::atomic<int> successCount{0};
    std::atomic<int> failCount{0};
    const int NUM_THREADS = 10;

    std::vector<std::thread> threads;

    for (int i = 0; i < NUM_THREADS; i++) {
        threads.emplace_back([&userManager, &successCount, &failCount]() {
            auto result = userManager.registerUser("SharedUsername");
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

    EXPECT_EQ(successCount.load(), 1, "Only one thread should succeed with duplicate username");
    EXPECT_EQ(failCount.load(), NUM_THREADS - 1, "All other threads should fail");
}

TEST(MessageContainsSender) {
    ChatMessage msg("Alice", "Hello!");

    EXPECT_EQ(msg.sender, "Alice", "Message should contain sender");
}

TEST(MessageContainsContent) {
    ChatMessage msg("Bob", "Test message");

    EXPECT_EQ(msg.content, "Test message", "Message should contain content");
}

TEST(MessageHasTimestamp) {
    ChatMessage msg("Charlie", "Hello");

    EXPECT_FALSE(msg.timestamp.empty(), "Message should have timestamp");
}

TEST(MessageFormatIncludesSenderAndContent) {
    ChatMessage msg("Dave", "Hello everyone!", "2024-01-01 12:00:00");

    std::string formatted = msg.format();

    EXPECT_NE_NPOS(formatted.find("Dave"), "Formatted message should include sender");
    EXPECT_NE_NPOS(formatted.find("Hello everyone!"), "Formatted message should include content");
    EXPECT_NE_NPOS(formatted.find("2024-01-01 12:00:00"), "Formatted message should include timestamp");
}

TEST(MessageFormatIsCorrect) {
    ChatMessage msg("Eve", "Hi", "2024-01-01 10:00:00");

    std::string expected = "[2024-01-01 10:00:00] Eve: Hi";
    EXPECT_EQ(msg.format(), expected, "Message format should match expected pattern");
}

TEST(MessageHasValidSenderTrue) {
    ChatMessage msg("Frank", "Message");

    EXPECT_TRUE(msg.hasValidSender(), "Message with sender should have valid sender");
}

TEST(MessageHasValidSenderFalseWhenEmpty) {
    ChatMessage msg("", "Anonymous message");

    EXPECT_FALSE(msg.hasValidSender(), "Message without sender should not have valid sender");
}

TEST(MessageDefaultConstructor) {
    ChatMessage msg;

    EXPECT_TRUE(msg.sender.empty(), "Default message should have empty sender");
    EXPECT_TRUE(msg.content.empty(), "Default message should have empty content");
}

TEST(MessageCustomTimestamp) {
    ChatMessage msg("Grace", "Test", "2024-12-25 15:30:00");

    EXPECT_EQ(msg.timestamp, "2024-12-25 15:30:00", "Custom timestamp should be preserved");
}

TEST(MessageWithRoomID) {
    ChatMessage msg("Henry", "general", "Hello room!", "2024-01-01 12:00:00");

    EXPECT_EQ(msg.sender, "Henry");
    EXPECT_EQ(msg.roomID, "general");
    EXPECT_EQ(msg.content, "Hello room!");
}

TEST(MessageToJsonContainsSender) {
    ChatMessage msg("Ivan", "Test content", "2024-01-01 12:00:00");

    nlohmann::json j = msg.toJson();

    EXPECT_EQ(j["sender"].get<std::string>(), "Ivan");
    EXPECT_EQ(j["content"].get<std::string>(), "Test content");
    EXPECT_EQ(j["timestamp"].get<std::string>(), "2024-01-01 12:00:00");
}

TEST(MessageFromJsonPreservesSender) {
    nlohmann::json j = {
        {"sender", "Julia"},
        {"content", "Test message"},
        {"timestamp", "2024-01-01 12:00:00"},
        {"roomID", "general"}
    };

    ChatMessage msg = ChatMessage::fromJson(j);

    EXPECT_EQ(msg.sender, "Julia");
    EXPECT_EQ(msg.content, "Test message");
    EXPECT_EQ(msg.timestamp, "2024-01-01 12:00:00");
}

TEST(MessageSerializationRoundTrip) {
    ChatMessage original("Kevin", "Original message", "2024-01-01 12:00:00");

    nlohmann::json j = original.toJson();
    ChatMessage restored = ChatMessage::fromJson(j);

    EXPECT_EQ(restored.sender, original.sender, "Sender should survive round-trip");
    EXPECT_EQ(restored.content, original.content, "Content should survive round-trip");
    EXPECT_EQ(restored.timestamp, original.timestamp, "Timestamp should survive round-trip");
}

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "User Story #2: User Login / Identity Tests" << std::endl;
    std::cout << "========================================\n" << std::endl;

    std::cout << "\n--- Username required before joining ---\n" << std::endl;
    RUN_TEST(EmptyUsernameRejected);
    RUN_TEST(WhitespaceOnlyUsernameRejected);
    RUN_TEST(TabOnlyUsernameRejected);
    RUN_TEST(NewlineOnlyUsernameRejected);
    RUN_TEST(ValidUsernameAccepted);
    RUN_TEST(UsernameWithNumbersAccepted);
    RUN_TEST(UsernameWithSpecialCharsAccepted);
    RUN_TEST(UsernameAtMaxLengthAccepted);
    RUN_TEST(UsernameTooLongRejected);
    RUN_TEST(ValidateUsernameFunction);

    std::cout << "\n--- Duplicate usernames rejected ---\n" << std::endl;
    RUN_TEST(DuplicateUsernameRejected);
    RUN_TEST(IsUsernameTakenForExistingUser);
    RUN_TEST(IsUsernameTakenForNonExistingUser);
    RUN_TEST(UsernameAvailableAfterUserLeaves);
    RUN_TEST(MultipleUniqueUsersAccepted);
    RUN_TEST(CaseSensitiveDifferentUsers);
    RUN_TEST(RemoveUserDecreasesCount);
    RUN_TEST(ConcurrentDuplicateUsernameRejection);

    std::cout << "\n--- Username shown beside messages ---\n" << std::endl;
    RUN_TEST(MessageContainsSender);
    RUN_TEST(MessageContainsContent);
    RUN_TEST(MessageHasTimestamp);
    RUN_TEST(MessageFormatIncludesSenderAndContent);
    RUN_TEST(MessageFormatIsCorrect);
    RUN_TEST(MessageHasValidSenderTrue);
    RUN_TEST(MessageHasValidSenderFalseWhenEmpty);
    RUN_TEST(MessageDefaultConstructor);
    RUN_TEST(MessageCustomTimestamp);
    RUN_TEST(MessageWithRoomID);
    RUN_TEST(MessageToJsonContainsSender);
    RUN_TEST(MessageFromJsonPreservesSender);
    RUN_TEST(MessageSerializationRoundTrip);

    std::cout << "\n========================================" << std::endl;
    std::cout << "Test Results: " << tests_passed << " passed, " << tests_failed << " failed" << std::endl;
    std::cout << "========================================\n" << std::endl;

    return tests_failed > 0 ? 1 : 0;
}
