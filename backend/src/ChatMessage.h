#ifndef CHAT_MESSAGE_H
#define CHAT_MESSAGE_H

#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <nlohmann/json.hpp>

class ChatMessage {
public:
    std::string sender;
    std::string roomID;
    std::string content;
    std::string timestamp;

    ChatMessage() = default;

    ChatMessage(const std::string& sender, const std::string& content)
        : sender(sender), roomID(""), content(content),
          timestamp(getCurrentTimestamp()) {}

    ChatMessage(const std::string& sender, const std::string& content,
                const std::string& timestamp)
        : sender(sender), roomID(""), content(content), timestamp(timestamp) {}

    ChatMessage(const std::string& sender, const std::string& roomID,
                const std::string& content, const std::string& timestamp)
        : sender(sender), roomID(roomID), content(content),
          timestamp(timestamp) {}

    std::string format() const {
        return "[" + timestamp + "] " + sender + ": " + content;
    }

    bool hasValidSender() const {
        return !sender.empty();
    }

    static std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t time = std::chrono::system_clock::to_time_t(now);
        std::tm* tm = std::localtime(&time);

        std::ostringstream oss;
        oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

    nlohmann::json toJson() const {
        return nlohmann::json{
            {"sender",    sender},
            {"roomID",    roomID},
            {"content",   content},
            {"timestamp", timestamp}
        };
    }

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
