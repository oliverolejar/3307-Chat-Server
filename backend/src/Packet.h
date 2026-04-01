#ifndef PACKET_H
#define PACKET_H

#include <string>
#include <stdexcept>
#include <nlohmann/json.hpp>

class Packet {
public:
    std::string type;
    nlohmann::json payload;

    Packet() = default;

    Packet(const std::string& t, const nlohmann::json& p)
        : type(t), payload(p) {}

    ~Packet() = default;

    std::string serialize() const {
        nlohmann::json j = nlohmann::json{
            {"type", type},
            {"payload", payload}
        };
        return j.dump();
    }

    static Packet deserialize(const std::string& packet_data) {
        nlohmann::json j = nlohmann::json::parse(packet_data);

        if (!j.contains("type") || !j["type"].is_string()) {
            throw std::runtime_error("Packet is missing a valid 'type' field");
        }

        if (!j.contains("payload")) {
            throw std::runtime_error("Packet is missing a 'payload' field");
        }

        return Packet(j["type"].get<std::string>(), j["payload"]);
    }
};

#endif
