/**
 * @file UserManager.h
 * @brief Declares the UserManager class responsible for validating and tracking usernames.
 * 
 * UserManager provides thread-safe operations for validating usernames,
 * registering users, removing users, and checking whether a username
 * is already taken. It ensures that usernames meet formatting rules
 * and remain unique across the server. This class is used by ServerState
 * during client authentication.
 * 
 * @author Arjun Krishnatry
 */

#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <string>
#include <set>
#include <mutex>

/**
 * @class UserManager
 * @brief Validates and manages registered usernames.
 * 
 * UserManager enforces username rules (non-empty, not whitespace-only,
 * length limits) and ensures uniqueness. All operations are thread-safe.
 */
class UserManager {
public:
    /**
     * @brief Represents the result of a username validation or registration attempt.
     */
    struct ValidationResult {
        bool success;       ///< Whether the operaton succeeded.
        std::string error;  ///< Error message if validation failed.
    };

    /**
     * @brief Constructs a UserManager with no registered users.
     */
    UserManager() = default;

    /**
     * @brief Validates a username without registering it.
     * 
     * Checks for empty strings, whitespace-only names, and length limits.
     * 
     * @param username The username to validate.
     * @return A ValidationResult indicating success or failure.
     */
    ValidationResult validateUsername(const std::string& username) const;

    /**
     * @brief Registers a username if it is valid and not already taken.
     * 
     * Performs validation and then inserts the username into the registry.
     * 
     * @param username The username to register.
     * @return A ValidationResult indicating success or failure.
     */
    ValidationResult registerUser(const std::string& username);

    /**
     * @brief Removes a username from the registry.
     * @param username The username to remove.
     */
    void removeUser(const std::string& username);

    /**
     * @brief Checks whether a username is already registered.
     * @param username The username to check.
     * @return True if the username is taken, false otherwise.
     */
    bool isUsernameTaken(const std::string& username) const;

    /**
     * @brief Returns the number of registered users.
     */
    size_t getUserCount() const;

    /// Maximum allowed username length.
    static constexpr size_t MAX_USERNAME_LENGTH = 32;

private:
    mutable std::mutex mutex_;      ///< Protects access to the user set.
    std::set<std::string> users_;   ///< Set of registered usernames.
};

#endif
