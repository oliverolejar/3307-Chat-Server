#ifndef PACKET_H
#define PACKET_H

#include <string>
#include <nlohmann/json.hpp>

class Packet {
public:
    std::string type;
    nlohmann::json payload;

    Packet();

    Packet(const std::string& t, const nlohmann::json& p) {
        type = t;
        payload = p;
    };

    ~Packet();

    std::string serialize() {
        nlohmann::json j = nlohmann::json{
            {"type", type},
            {"payload", payload}
        };
        return j.dump();
    }

    static Packet deserialize(const std::string& packet_data) {
        nlohmann::json j = nlohmann::json::parse(packet_data);
        return Packet(j["type"].get<std::string>(), j["payload"]);
    }
};

#endif // PACKET_H
