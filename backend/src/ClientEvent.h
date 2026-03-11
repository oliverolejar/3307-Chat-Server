#ifndef CLIENT_EVENT_H
#define CLIENT_EVENT_H

#include <string>
#include <nlohmann/json.hpp>

struct ClientEvent {
    std::string type;
    nlohmann::json data;
};

#endif
