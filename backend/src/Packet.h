/**
 * @file Packet.h
 * @brief Defines the Packet class used for serializing and deserializing network packets.
 * 
 * The Packet class represents a structured message exchanged between the client
 * and server. Each packet contains a string-based type identifier
 * and a JSON payload. The class provides helper functions for serialization,
 * strict deserialization, and safe deserialization using std::optional.
 * It is also used throughout the networking layer to ensure
 * consistent message formatting and parsing.
 * 
 * @authors Gordon Su, Arjun Krishnatry
 */

#ifndef PACKET_H
#define PACKET_H

#include <string>
#include <optional>
#include <nlohmann/json.hpp>

/**
 * @class Packet
 * @brief Represents a typed JSON-based network packet.
 * 
 * A Packet contains a message type and a JSON payload. It can be serialized
 * into a string for transmission or deserialized back into a Packet object.
 * The class also provides a safe deserialization method that returns
 * std::optional to avoid exceptions.
 */

class Packet {
public:
    std::string type;       ///< The packet type identifier.
    nlohmann::json payload; ///< The JSON payload containing message data.

    /**
     * @brief Default constructor for an empty packet.
     */
    Packet() = default;

    /**
     * @brief Constructs a packet with a type and payload.
     * @param t The packet type.
     * @param p The JSON payload.
     */
    Packet(const std::string& t, const nlohmann::json& p)
        : type(t), payload(p) {}

        /**
         * @brief Default destructor.
         */
    ~Packet() = default;

    /**
     * @brief Serializes the packet into a JSON string.
     * @return A string containing the serialized packet.
     */
    std::string serialize() const {
        nlohmann::json j = nlohmann::json{
            {"type", type},
            {"payload", payload}
        };
        return j.dump();
    }

    /**
     * @brief Deserializes a JSON string into a Packet object.
     * 
     * This method throws an exception if the input is invalid
     * or missing required fields.
     * 
     * @param packet_data The serialized packet string.
     * @return A Packet object constructed from the JSON data.
     * @throws std::runtime_error If required fields are missing or invalid.
     */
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

    /**
     * @brief Attempts to deserialize a packet without throwing exceptions.
     * 
     * If the packet is invalid or cannot be parsed, this method returns
     * std::nullopt instead of throwing.
     * 
     * @param packet_data The serialized packet string.
     * @return An optional Packet object.
     */
    static std::optional<Packet> tryDeserialize(const std::string& packet_data) {
        try {
            nlohmann::json j = nlohmann::json::parse(packet_data);
            if (!j.contains("type") || !j["type"].is_string()) {
                return std::nullopt;
            }
            if (!j.contains("payload")) {
                return std::nullopt;
            }
            return Packet(j["type"].get<std::string>(), j["payload"]);
        } catch (const nlohmann::json::exception&) {
            return std::nullopt;
        }
    }

    /**
     * @brief Checks whether the packet contains a valid type.
     * @return True if the packet has a non-empty type string.
     */
    bool isValid() const {
        return !type.empty();
    }
};

#endif
