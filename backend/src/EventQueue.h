#ifndef EVENT_QUEUE_H
#define EVENT_QUEUE_H

#include <queue>
#include <mutex>
#include "ClientEvent.h"

class EventQueue {
public:
    void push(ClientEvent event);
    ClientEvent tryPop();
    bool empty();

private:
    std::queue<ClientEvent> events;
    std::mutex mutex;
};

#endif
