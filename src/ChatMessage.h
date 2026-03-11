#ifndef CHAT_MESSAGE_H
#define CHAT_MESSAGE_H

#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <nlohmann/json.hpp>

/**
 * User Login / Identity
 *
 * ChatMessage represents a message with sender identification.
 * Ensures username is shown beside messages.
 *
 */
class ChatMessage {
public:
    std::string sender;
    std::string roomID;
    std::string content;
    std::string timestamp;

    // -------------------------------------------------------------------------
    // Constructors
    // -------------------------------------------------------------------------

    ChatMessage() = default;

    // Original 2-arg constructor (no roomID) — preserved for existing tests
    ChatMessage(const std::string& sender, const std::string& content)
        : sender(sender), roomID(""), content(content),
          timestamp(getCurrentTimestamp()) {}

    // Original 3-arg constructor (no roomID) — preserved for existing tests
    ChatMessage(const std::string& sender, const std::string& content,
                const std::string& timestamp)
        : sender(sender), roomID(""), content(content), timestamp(timestamp) {}

    // Full 4-arg constructor 
    ChatMessage(const std::string& sender, const std::string& roomID,
                const std::string& content, const std::string& timestamp)
        : sender(sender), roomID(roomID), content(content),
          timestamp(timestamp) {}

    // Format message for display: [timestamp] sender: content
    std::string format() const {
        return "[" + timestamp + "] " + sender + ": " + content;
    }

    // Check if message has a valid (non-empty) sender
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


    // Serialize this ChatMessage to a JSON object
    nlohmann::json toJson() const {
        return nlohmann::json{
            {"sender",    sender},
            {"roomID",    roomID},
            {"content",   content},
            {"timestamp", timestamp}
        };
    }

    // Deserialize a ChatMessage from a JSON object
    static ChatMessage fromJson(const nlohmann::json& j) {
        return ChatMessage(
            j.value("sender",    ""),
            j.value("roomID",    ""),
            j.value("content",   ""),
            j.value("timestamp", "")
        );
    }
};

#endif // CHAT_MESSAGE_H
