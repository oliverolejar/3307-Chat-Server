#ifndef CHAT_MESSAGE_H
#define CHAT_MESSAGE_H

#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

/**
 * User Story #2: User Login / Identity
 *
 * ChatMessage represents a message with sender identification.
 * Ensures username is shown beside messages.
 */
class ChatMessage {
public:
    std::string sender;
    std::string content;
    std::string timestamp;

    ChatMessage() = default;

    ChatMessage(const std::string& sender, const std::string& content)
        : sender(sender), content(content), timestamp(getCurrentTimestamp()) {}

    ChatMessage(const std::string& sender, const std::string& content, const std::string& timestamp)
        : sender(sender), content(content), timestamp(timestamp) {}

    // Format message for display: [timestamp] sender: content
    std::string format() const {
        return "[" + timestamp + "] " + sender + ": " + content;
    }

    // Check if message has a valid sender
    bool hasValidSender() const {
        return !sender.empty();
    }

    // Get current timestamp as string
    static std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t time = std::chrono::system_clock::to_time_t(now);
        std::tm* tm = std::localtime(&time);

        std::ostringstream oss;
        oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }
};

#endif // CHAT_MESSAGE_H
