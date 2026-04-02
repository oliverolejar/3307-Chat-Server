/**
 * @file UserManager.cpp
 * @brief Implements the UserManager class for validating and tracking usernames.
 * 
 * This file contains the logic for username validation, registration,
 * removal, and uniqueness checks. All operations are thread-safe.
 * 
 * @author Arjun Krishnatry
 */

#include "UserManager.h"

UserManager::ValidationResult UserManager::validateUsername(const std::string& username) const {
    if (username.empty()) {
        return {false, "Username is required"};
    }

    bool hasNonWhitespace = false;
    for (char c : username) {
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            hasNonWhitespace = true;
            break;
        }
    }
    if (!hasNonWhitespace) {
        return {false, "Username cannot be only whitespace"};
    }

    if (username.length() > MAX_USERNAME_LENGTH) {
        return {false, "Username must be 32 characters or less"};
    }

    return {true, ""};
}

UserManager::ValidationResult UserManager::registerUser(const std::string& username) {
    ValidationResult validation = validateUsername(username);
    if (!validation.success) {
        return validation;
    }

    std::lock_guard<std::mutex> lock(mutex_);

    if (users_.find(username) != users_.end()) {
        return {false, "Username already taken"};
    }

    users_.insert(username);
    return {true, ""};
}

void UserManager::removeUser(const std::string& username) {
    std::lock_guard<std::mutex> lock(mutex_);
    users_.erase(username);
}

bool UserManager::isUsernameTaken(const std::string& username) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return users_.find(username) != users_.end();
}

size_t UserManager::getUserCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return users_.size();
}
