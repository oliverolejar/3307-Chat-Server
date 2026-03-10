#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <string>
#include <set>
#include <mutex>

/**
 * User Story #2: User Login / Identity
 *
 * UserManager handles user registration and validation.
 * - Validates usernames (non-empty, length limits)
 * - Prevents duplicate usernames
 * - Tracks connected users
 */
class UserManager {
public:
    // Validation result with error message
    struct ValidationResult {
        bool success;
        std::string error;
    };

    UserManager() = default;

    // Validate username format (empty check, length check)
    ValidationResult validateUsername(const std::string& username) const;

    // Register a user. Returns false if username is taken or invalid.
    ValidationResult registerUser(const std::string& username);

    // Remove a user
    void removeUser(const std::string& username);

    // Check if username is already taken
    bool isUsernameTaken(const std::string& username) const;

    // Get count of connected users
    size_t getUserCount() const;

    // Maximum allowed username length
    static constexpr size_t MAX_USERNAME_LENGTH = 32;

private:
    mutable std::mutex mutex_;
    std::set<std::string> users_;
};

#endif // USER_MANAGER_H
