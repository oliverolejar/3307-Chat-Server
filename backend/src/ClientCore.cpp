/**
 * @file ClientCore.cpp
 * @brief Implements the ClientCore class for managing client-side networking.
 * 
 * This file contains the implementation of ClientCore, including
 * connection handling, message sending, room management,
 * asynchronous packet reading, and event dispatching to the UI layer.
 * 
 * @authors Oliver Olejar, Gian Repaso, Arjun Krishnatry
 */

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <iostream>
#include "ClientCore.h"
#include "ClientEvent.h"

ClientCore::ClientCore() : socket(ioContext), connected(false) {}

ClientCore::~ClientCore() {
    stop();
}

void ClientCore::pushEvent(const std::string& type, const nlohmann::json& data) {
    ClientEvent event;
    event.type = type;
    event.data = data;
    eventQueue.push(event);
}

bool ClientCore::connect(std::string address, int port, std::string username, int timeoutSeconds) {
    disconnect();
    lastError.clear();

    if (address.empty()) {
        lastError = "Server address cannot be empty";
        pushEvent("error", {{"message", lastError}});
        return false;
    }

    if (port <= 0 || port > 65535) {
        lastError = "Port must be between 1 and 65535";
        pushEvent("error", {{"message", lastError}});
        return false;
    }

    try {
        ioContext.restart();

        asio::ip::tcp::resolver resolver(ioContext);
        std::error_code resolveEc;
        asio::ip::tcp::resolver::results_type endpoints =
            resolver.resolve(address, std::to_string(port), resolveEc);

        if (resolveEc) {
            lastError = "Could not resolve server address: " + resolveEc.message();
            pushEvent("error", {{"message", lastError}});
            return false;
        }

        bool connectFinished = false;
        bool timedOut = false;
        std::error_code connectEc;

        asio::steady_timer timer(ioContext);
        if (timeoutSeconds <= 0) {
            timeoutSeconds = 5;
        }

        timer.expires_after(std::chrono::seconds(timeoutSeconds));
        timer.async_wait([this, &timedOut, &connectFinished](const std::error_code& ec) {
            if (!ec && !connectFinished) {
                timedOut = true;
                std::error_code ignored;
                socket.cancel(ignored);
                socket.close(ignored);
            }
        });

        asio::async_connect(
            socket,
            endpoints,
            [&connectFinished, &connectEc, &timer]
            (const std::error_code& ec, const asio::ip::tcp::endpoint&) {
                connectEc = ec;
                connectFinished = true;
                std::error_code ignored;
                timer.cancel(ignored);
            }
        );

        while (!connectFinished && !timedOut) {
            ioContext.run_one();
        }

        if (timedOut) {
            lastError = "Connection timed out after " + std::to_string(timeoutSeconds) + " seconds";
            pushEvent("error", {{"message", lastError}});
            return false;
        }

        if (connectEc) {
            lastError = "Could not connect to server: " + connectEc.message();
            pushEvent("error", {{"message", lastError}});
            return false;
        }

        this->username = username;
        connected = true;

        Packet login("login", {{"username", username}});
        std::string data = login.serialize() + "\n";
        asio::write(socket, asio::buffer(data));

        pushEvent("system", {
            {"message", "Connected to " + address + ":" + std::to_string(port)}
        });

        ioContext.restart();
        start();
        return true;
    }
    catch (const std::exception& e) {
        connected = false;
        lastError = std::string("Could not connect to server: ") + e.what();

        std::error_code ec;
        if (socket.is_open()) {
            socket.close(ec);
        }

        pushEvent("error", {{"message", lastError}});
        return false;
    }
}

void ClientCore::disconnect() {
    connected = false;

    std::error_code ec;
    if (socket.is_open()) {
        socket.close(ec);
    }

    ioContext.stop();

    if (networkThread.joinable() &&
        std::this_thread::get_id() != networkThread.get_id()) {
        networkThread.join();
    }
}

void ClientCore::sendMessage(std::string content, std::string roomID) {
    if (!connected || !socket.is_open()) {
        pushEvent("error", {{"message", "You are not connected to a server"}});
        return;
    }

    if (content.empty()) {
        pushEvent("error", {{"message", "Message content cannot be empty"}});
        return;
    }

    std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm* tm = std::localtime(&time);

    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");

    Packet packet;
    packet.type = "message";
    packet.payload = {
        {"sender",    username},
        {"roomID",    roomID},
        {"content",   content},
        {"timestamp", oss.str()}
    };

    try {
        std::string data = packet.serialize() + "\n";
        asio::write(socket, asio::buffer(data));
    }
    catch (const std::exception& e) {
        connected = false;

        std::error_code ec;
        if (socket.is_open()) {
            socket.close(ec);
        }

        pushEvent("disconnected", {
            {"message", std::string("Connection lost while sending message: ") + e.what()}
        });
    }
}

void ClientCore::createRoom(const std::string& roomID) {
    if (!connected || !socket.is_open()) {
        return;
    }

    Packet packet("create_room", {{"roomID", roomID}});

    try {
        std::string data = packet.serialize() + "\n";
        asio::write(socket, asio::buffer(data));
    }
    catch (const std::exception& e) {
        connected = false;

        std::error_code ec;
        if (socket.is_open()) {
            socket.close(ec);
        }

        pushEvent("disconnected", {
            {"message", std::string("Connection lost while creating room: ") + e.what()}
        });
    }
}

void ClientCore::deleteRoom(const std::string& roomID) {
    if (!connected || !socket.is_open()) {
        return;
    }

    Packet packet("delete_room", {{"roomID", roomID}});

    try {
        std::string data = packet.serialize() + "\n";
        asio::write(socket, asio::buffer(data));
    }
    catch (const std::exception& e) {
        connected = false;

        std::error_code ec;
        if (socket.is_open()) {
            socket.close(ec);
        }

        pushEvent("disconnected", {
            {"message", std::string("Connection lost while deleting room: ") + e.what()}
        });
    }
}

void ClientCore::joinRoom(std::string roomID) {
    if (!connected || !socket.is_open()) {
        return;
    }

    Packet packet("join_room", {{"roomID", roomID}});

    try {
        std::string data = packet.serialize() + "\n";
        asio::write(socket, asio::buffer(data));
    }
    catch (const std::exception& e) {
        connected = false;

        std::error_code ec;
        if (socket.is_open()) {
            socket.close(ec);
        }

        pushEvent("disconnected", {
            {"message", std::string("Connection lost while joining room: ") + e.what()}
        });
    }
}

void ClientCore::requestOnlineUsers() {
    if (!connected || !socket.is_open()) {
        return;
    }

    Packet packet("request_online_users", {});

    try {
        std::string data = packet.serialize() + "\n";
        asio::write(socket, asio::buffer(data));
    }
    catch (const std::exception& e) {
        connected = false;

        std::error_code ec;
        if (socket.is_open()) {
            socket.close(ec);
        }

        pushEvent("disconnected", {
            {"message", std::string("Connection lost: ") + e.what()}
        });
    }
}

EventQueue& ClientCore::getEventQueue() {
    return eventQueue;
}

void ClientCore::start() {
    readLoop();

    if (!networkThread.joinable()) {
        networkThread = std::thread([this]() {
            try {
                ioContext.run();
            }
            catch (const std::exception& e) {
                pushEvent("error", {
                    {"message", std::string("Network thread failed: ") + e.what()}
                });
            }
        });
    }
}

void ClientCore::stop() {
    disconnect();
}

void ClientCore::readLoop() {
    std::shared_ptr<asio::streambuf> buffer = std::make_shared<asio::streambuf>();

    asio::async_read_until(
        socket,
        *buffer,
        '\n',
        [this, buffer](std::error_code ec, std::size_t) {
            if (ec) {
                bool wasConnected = connected;
                connected = false;

                std::error_code closeEc;
                if (socket.is_open()) {
                    socket.close(closeEc);
                }

                if (wasConnected) {
                    std::string message = "Connection to server was lost";
                    if (ec == asio::error::eof) {
                        message = "Server closed the connection";
                    } else if (ec == asio::error::connection_reset) {
                        message = "Connection was reset by the server";
                    } else {
                        message = "Network error: " + ec.message();
                    }

                    pushEvent("disconnected", {{"message", message}});
                }
                return;
            }

            std::istream stream(buffer.get());
            std::string line;
            std::getline(stream, line);

            try {
                Packet packet = Packet::deserialize(line);

                ClientEvent event;
                event.type = packet.type;
                event.data = packet.payload;
                eventQueue.push(event);

                readLoop();
            }
            catch (const std::exception& e) {
                connected = false;

                std::error_code closeEc;
                if (socket.is_open()) {
                    socket.close(closeEc);
                }

                pushEvent("error", {
                    {"message", std::string("Received corrupted packet: ") + e.what()}
                });
                pushEvent("disconnected", {
                    {"message", "Disconnected because the server sent invalid data"}
                });
            }
        }
    );
}

bool ClientCore::isConnected() const {
    return connected;
}

std::string ClientCore::getLastError() const {
    return lastError;
}
