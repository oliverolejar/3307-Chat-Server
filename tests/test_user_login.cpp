/**
 * Test File: test_user_login.cpp
 *
 * User Story #2: User Login / Identity
 *
 * As a user, I can choose a username when connecting so that my messages
 * are identifiable.
 *
 * Acceptance Tests:
 * 1. Username required before joining
 * 2. Duplicate usernames rejected
 * 3. Username shown beside messages
 */

#include <gtest/gtest.h>
#include "UserManager.h"
#include "ChatMessage.h"

// ============================================================================
// Test Fixture
// ============================================================================
class UserLoginTest : public ::testing::Test {
protected:
    UserManager userManager;
};

// ============================================================================
// Acceptance Test 1: Username Required Before Joining
// ============================================================================

TEST_F(UserLoginTest, EmptyUsername_IsRejected) {
    auto result = userManager.registerUser("");

    EXPECT_FALSE(result.success);
    EXPECT_EQ(result.error, "Username is required");
}

TEST_F(UserLoginTest, WhitespaceOnlyUsername_IsRejected) {
    auto result = userManager.registerUser("   ");

    EXPECT_FALSE(result.success);
    EXPECT_EQ(result.error, "Username cannot be only whitespace");
}

TEST_F(UserLoginTest, ValidUsername_IsAccepted) {
    auto result = userManager.registerUser("Alice");

    EXPECT_TRUE(result.success);
    EXPECT_TRUE(result.error.empty());
}

TEST_F(UserLoginTest, UsernameWithNumbers_IsAccepted) {
    auto result = userManager.registerUser("User123");

    EXPECT_TRUE(result.success);
}

TEST_F(UserLoginTest, UsernameWithUnderscore_IsAccepted) {
    auto result = userManager.registerUser("test_user");

    EXPECT_TRUE(result.success);
}

TEST_F(UserLoginTest, UsernameAtMaxLength_IsAccepted) {
    std::string maxUsername(32, 'a');
    auto result = userManager.registerUser(maxUsername);

    EXPECT_TRUE(result.success);
}

TEST_F(UserLoginTest, UsernameTooLong_IsRejected) {
    std::string longUsername(33, 'x');
    auto result = userManager.registerUser(longUsername);

    EXPECT_FALSE(result.success);
    EXPECT_EQ(result.error, "Username must be 32 characters or less");
}

TEST_F(UserLoginTest, ValidateUsername_EmptyFails) {
    auto result = userManager.validateUsername("");

    EXPECT_FALSE(result.success);
    EXPECT_EQ(result.error, "Username is required");
}

TEST_F(UserLoginTest, ValidateUsername_ValidPasses) {
    auto result = userManager.validateUsername("ValidUser");

    EXPECT_TRUE(result.success);
}

// ============================================================================
// Acceptance Test 2: Duplicate Usernames Rejected
// ============================================================================

TEST_F(UserLoginTest, FirstUser_IsAccepted) {
    auto result = userManager.registerUser("Bob");

    EXPECT_TRUE(result.success);
    EXPECT_EQ(userManager.getUserCount(), 1);
}

TEST_F(UserLoginTest, DuplicateUsername_IsRejected) {
    userManager.registerUser("Charlie");
    auto result = userManager.registerUser("Charlie");

    EXPECT_FALSE(result.success);
    EXPECT_EQ(result.error, "Username already taken");
}

TEST_F(UserLoginTest, IsUsernameTaken_TrueForExisting) {
    userManager.registerUser("Dave");

    EXPECT_TRUE(userManager.isUsernameTaken("Dave"));
}

TEST_F(UserLoginTest, IsUsernameTaken_FalseForNonExisting) {
    EXPECT_FALSE(userManager.isUsernameTaken("NonExistent"));
}

TEST_F(UserLoginTest, UsernameAvailable_AfterUserLeaves) {
    userManager.registerUser("Eve");
    userManager.removeUser("Eve");

    auto result = userManager.registerUser("Eve");

    EXPECT_TRUE(result.success);
}

TEST_F(UserLoginTest, MultipleUniqueUsers_AllAccepted) {
    EXPECT_TRUE(userManager.registerUser("User1").success);
    EXPECT_TRUE(userManager.registerUser("User2").success);
    EXPECT_TRUE(userManager.registerUser("User3").success);

    EXPECT_EQ(userManager.getUserCount(), 3);
}

TEST_F(UserLoginTest, CaseSensitive_DifferentUsers) {
    userManager.registerUser("alice");
    auto result = userManager.registerUser("Alice");

    // Usernames are case-sensitive
    EXPECT_TRUE(result.success);
    EXPECT_EQ(userManager.getUserCount(), 2);
}

TEST_F(UserLoginTest, RemoveUser_DecreasesCount) {
    userManager.registerUser("Frank");
    userManager.registerUser("Grace");
    EXPECT_EQ(userManager.getUserCount(), 2);

    userManager.removeUser("Frank");
    EXPECT_EQ(userManager.getUserCount(), 1);
}

// ============================================================================
// Acceptance Test 3: Username Shown Beside Messages
// ============================================================================

TEST_F(UserLoginTest, Message_ContainsSender) {
    ChatMessage msg("Alice", "Hello!");

    EXPECT_EQ(msg.sender, "Alice");
}

TEST_F(UserLoginTest, Message_ContainsContent) {
    ChatMessage msg("Bob", "Test message");

    EXPECT_EQ(msg.content, "Test message");
}

TEST_F(UserLoginTest, Message_HasTimestamp) {
    ChatMessage msg("Charlie", "Hello");

    EXPECT_FALSE(msg.timestamp.empty());
}

TEST_F(UserLoginTest, Message_FormatIncludesSender) {
    ChatMessage msg("Dave", "Hello everyone!", "2024-01-01 12:00:00");

    std::string formatted = msg.format();

    EXPECT_NE(formatted.find("Dave"), std::string::npos);
    EXPECT_NE(formatted.find("Hello everyone!"), std::string::npos);
    EXPECT_NE(formatted.find("2024-01-01 12:00:00"), std::string::npos);
}

TEST_F(UserLoginTest, Message_FormatIsCorrect) {
    ChatMessage msg("Eve", "Hi", "2024-01-01 10:00:00");

    std::string expected = "[2024-01-01 10:00:00] Eve: Hi";
    EXPECT_EQ(msg.format(), expected);
}

TEST_F(UserLoginTest, Message_HasValidSender_True) {
    ChatMessage msg("Frank", "Message");

    EXPECT_TRUE(msg.hasValidSender());
}

TEST_F(UserLoginTest, Message_HasValidSender_FalseWhenEmpty) {
    ChatMessage msg("", "Anonymous message");

    EXPECT_FALSE(msg.hasValidSender());
}

TEST_F(UserLoginTest, Message_DefaultConstructor) {
    ChatMessage msg;

    EXPECT_TRUE(msg.sender.empty());
    EXPECT_TRUE(msg.content.empty());
}

TEST_F(UserLoginTest, Message_CustomTimestamp) {
    ChatMessage msg("Grace", "Test", "2024-12-25 15:30:00");

    EXPECT_EQ(msg.timestamp, "2024-12-25 15:30:00");
}

// ============================================================================
// Main
// ============================================================================
int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
