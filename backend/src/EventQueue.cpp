/**
 * @file EventQueue.cpp
 * @brief Implements the EventQueue class for thread-safe event storage.
 * 
 * This file contains the implementation of EventQueue, including methods
 * for pushing events, popping events, and checking whether the queue is empty.
 * 
 * @author Oliver Olejar
 */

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
