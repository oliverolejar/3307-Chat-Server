/**
 * @file ClientEvent.h
 * @brief Defines the ClientEvent structure used to represent backend events.
 * 
 * A ClientEvent contains a string-based event type and an associated JSON payload.
 * These events are produced by ClientCore and consumed by the UI layer
 * (e.g. ChatFrame) to update the interface based on server activity.
 * 
 * Typical event types include "message", "online users", "error",
 * "disconnected", and "system".
 * 
 * @author Oliver Olejar
 */

#ifndef CLIENT_EVENT_H
#define CLIENT_EVENT_H

#include <string>
#include <nlohmann/json.hpp>

/**
 * @struct ClientEvent
 * @brief Represents a single event emitted by the backend.
 * 
 * Each event contains a type string and a JSON object with event-specific data.
 * Events are passed through EventQueue and processed by the UI.
 */
struct ClientEvent {
    std::string type;       ///< The event type identifier.
    nlohmann::json data;    ///< JSON payload containing event-specific fields.
};

#endif