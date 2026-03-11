#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <string>
#include <set>
#include <mutex>

class UserManager {
public:
    struct ValidationResult {
        bool success;
        std::string error;
    };

    UserManager() = default;

    ValidationResult validateUsername(const std::string& username) const;

    ValidationResult registerUser(const std::string& username);

    void removeUser(const std::string& username);

    bool isUsernameTaken(const std::string& username) const;

    size_t getUserCount() const;

    static constexpr size_t MAX_USERNAME_LENGTH = 32;

private:
    mutable std::mutex mutex_;
    std::set<std::string> users_;
};

#endif
