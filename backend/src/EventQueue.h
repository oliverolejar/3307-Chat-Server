/**
 * @file EventQueue.h
 * @brief Declares the EventQueue class used for thread-safe event handling.
 * 
 * EventQueue provides a simple thread-safe FIFO queue for ClientEvent objects.
 * It is used by ClientCore to push events from the networking thread
 * and by the UI (e.g. ChatFrame) to retrieve and process them safely.
 * 
 * @author Oliver Olejar
 */

#ifndef EVENT_QUEUE_H
#define EVENT_QUEUE_H

#include <queue>
#include <mutex>
#include "ClientEvent.h"

/**
 * @class EventQueue
 * @brief A thread-safe queue for storing and retrieving ClientEvent objects.
 * 
 * EventQueue ensures safe concurrent access using a mutex. It supports pushing
 * new events, attempting to pop events, and checking whether the queue is empty.
 */
class EventQueue {
public:
    /**
     * @brief Pushes a new event into the queue.
     * @param event The ClientEvent to add.
     */
    void push(ClientEvent event);

    /**
     * @brief Attempts to pop the next event from the queue.
     * 
     * If the queue is empty, a default-constructed ClientEvent is returned.
     * 
     * @return The next ClientEvent in the queue, or an empty event if none exist.
     */
    ClientEvent tryPop();

    /**
     * @brief Checks whether the queue is empty.
     * @return True if the queue contains no events.
     */
    bool empty();

private:
    std::queue<ClientEvent> events; ///< FIFO queue storing pending events.
    std::mutex mutex;               ///< Mutex protecting concurrent access.
};

#endif
