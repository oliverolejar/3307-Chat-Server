#include "EventQueue.h"

void EventQueue::push(ClientEvent event) {

    std::lock_guard<std::mutex> lock(mutex);
    events.push(event);
}

ClientEvent EventQueue::tryPop() {

    std::lock_guard<std::mutex> lock(mutex);

    if (events.empty()) {
        return ClientEvent{};
    }

    ClientEvent event = events.front();
    events.pop();
    return event;
}

bool EventQueue::empty() {

    std::lock_guard<std::mutex> lock(mutex);
    
    return events.empty();
}
