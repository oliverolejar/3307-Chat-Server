#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include "ClientCore.h"
#include "ClientEvent.h"

ClientCore::ClientCore() : socket(ioContext), connected(false) {}

ClientCore::~ClientCore() {
    stop();
}

void ClientCore::connect(std::string address, int port, std::string username) {

    asio::ip::tcp::resolver resolver(ioContext);

    asio::ip::tcp::resolver::results_type endpoints = resolver.resolve(address, std::to_string(port));
    asio::connect(socket, endpoints);

    this->username = username;
    connected = true;

    Packet login("login", { {"username", username} });
    std::string data = login.serialize() + "\n";
    asio::write(socket, asio::buffer(data));

    start();
}

void ClientCore::disconnect() {

    connected = false;
    socket.close();
    ioContext.stop();

    if (networkThread.joinable()) {
        networkThread.join();
    }
}

void ClientCore::sendMessage(std::string content, std::string roomID) {

    std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm* tm = std::localtime(&time);

    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");

    Packet packet;
    packet.type = "message";
    packet.payload = {
        {"senderID",  username},
        {"roomID",    roomID},
        {"content",   content},
        {"timestamp", oss.str()}
    };

    std::string data = packet.serialize() + "\n";
    asio::write(socket, asio::buffer(data));
}

EventQueue& ClientCore::getEventQueue() {
    return eventQueue;
}

void ClientCore::start() {
    readLoop();
    networkThread = std::thread([this]() { ioContext.run(); });
}

void ClientCore::stop() {
    disconnect();
}

void ClientCore::readLoop() {
    std::shared_ptr<asio::streambuf> buffer = std::make_shared<asio::streambuf>();

    asio::async_read_until(socket, *buffer, '\n',
        [this, buffer](std::error_code ec, std::size_t) {
            if (!ec) {
                std::istream stream(buffer.get());
                std::string line;

                std::getline(stream, line);

                Packet packet = Packet::deserialize(line);

                ClientEvent event;
                event.type = packet.type;
                event.data = packet.payload;

                eventQueue.push(event);
                readLoop();
            }
        }
    );
}
