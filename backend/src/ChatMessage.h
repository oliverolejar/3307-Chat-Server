/**
 * @file ChatMessage.h
 * @brief Defines the ChatMessage class used to represent chat messages.
 * 
 * ChatMessage stores the sender, room ID, message content, and timestamp
 * associated with a chat message. It provides helper functions
 * for formatting messages for display, generating timestamps,
 * and converting to/from JSON.
 * 
 * @authors Jinil Desai, Gordon Su
 */

#ifndef CHAT_MESSAGE_H
#define CHAT_MESSAGE_H

#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <nlohmann/json.hpp>

/**
 * @class ChatMessage
 * @brief Represents a single chat message with metadata.
 * 
 * A ChatMessage contains the sender name, room identifier, message content,
 * and timestamp. It supports formatting for display and JSON serialization
 * for communication with the backend.
 */

class ChatMessage {
public:
    std::string sender;     ///< The username of the message sender.
    std::string roomID;     ///< The room in which the message was sent.
    std::string content;    ///< The text content of the message.
    std::string timestamp;  ///< Timestamp of when the message was created.

    /**
     * @brief Default constructor for an empty message.
     */
    ChatMessage() = default;

    /**
     * @brief Constructs a message with sender and content.
     * 
     * Automatically assigns the current timestamp.
     * 
     * @param sender The sender's username.
     * @param content The message content.
     */
    ChatMessage(const std::string& sender, const std::string& content)
        : sender(sender), roomID(""), content(content),
          timestamp(getCurrentTimestamp()) {}

    /**
     * @brief Constructs a message with sender, content, and timestamp.
     * @param sender The sender's username.
     * @param content The message content.
     * @param timestamp The timestamp string.
     */
    ChatMessage(const std::string& sender, const std::string& content,
                const std::string& timestamp)
        : sender(sender), roomID(""), content(content), timestamp(timestamp) {}

    /**
     * @brief Constructs a message with full metadata.
     * @param sender The sender's username.
     * @param roomID The room identifier.
     * @param content The message content.
     * @param timestamp The timestamp string.
     */
    ChatMessage(const std::string& sender, const std::string& roomID,
                const std::string& content, const std::string& timestamp)
        : sender(sender), roomID(roomID), content(content),
          timestamp(timestamp) {}

    /**
     * @brief Formats the message for display in the chat window.
     * @return A formatted string containing timestamp, sender, and content.
     */
    std::string format() const {
        return "[" + timestamp + "] " + sender + ": " + content;
    }

    /**
     * @brief Checks whether the message has a valid sender.
     * @return True if the sender field is non-empty.
     */
    bool hasValidSender() const {
        return !sender.empty();
    }

    /**
     * @brief Generates a timestamp string for the current system time.
     * @return A formatted timestamp string (YYYY-MM-DD HH:MM:SS).
     */
    static std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t time = std::chrono::system_clock::to_time_t(now);
        std::tm* tm = std::localtime(&time);

        std::ostringstream oss;
        oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

    /**
     * @brief Converts the message into a JSON object.
     * @return A JSON representation of the message.
     */
    nlohmann::json toJson() const {
        return nlohmann::json{
            {"sender",    sender},
            {"roomID",    roomID},
            {"content",   content},
            {"timestamp", timestamp}
        };
    }

    /**
     * @brief Constructs a ChatMessage from a JSON object.
     * @param j The JSON object containing message fields.
     * @return A ChatMessage constructed from the JSON data.
     */
    static ChatMessage fromJson(const nlohmann::json& j) {
        return ChatMessage(
            j.value("sender",    ""),
            j.value("roomID",    ""),
            j.value("content",   ""),
            j.value("timestamp", "")
        );
    }
};

#endif
