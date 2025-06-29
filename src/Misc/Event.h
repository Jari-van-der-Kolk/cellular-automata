//
// Created by Jari on 24/03/2025.
//

#ifndef EVENT_H
#define EVENT_H

#include <iostream>
#include <functional>
#include <unordered_map>
#include <vector>
#include <atomic>

template<typename... Args>
class Event {
public:
    using Handler = std::function<void(Args...)>;
    using HandlerID = size_t;

    Event() : nextHandlerID(0) {}

    // Subscribe a persistent handler and return its ID.
    HandlerID subscribe(const Handler& handler) {
        return addHandler(handler, false);
    }

    // Subscribe a one-time handler and return its ID.
    HandlerID subscribeOnce(const Handler& handler) {
        return addHandler(handler, true);
    }

    // Unsubscribe a handler using its ID.
    void unsubscribe(HandlerID id) {
        handlers.erase(id);
    }

    // Notify all subscribers with the provided arguments.
    void notify(Args... args) {
        std::vector<HandlerID> toRemove;

        for (auto& [id, entry] : handlers) {
            entry.callback(args...);
            if (entry.once) {
                toRemove.push_back(id);
            }
        }

        // Remove one-time handlers after iteration to avoid iterator invalidation.
        for (HandlerID id : toRemove) {
            handlers.erase(id);
        }
    }

private:
    struct HandlerEntry {
        Handler callback;
        bool once;
    };

    std::unordered_map<HandlerID, HandlerEntry> handlers;
    std::atomic<HandlerID> nextHandlerID;

    HandlerID addHandler(const Handler& handler, bool once) {
        HandlerID id = nextHandlerID++;
        handlers[id] = HandlerEntry{handler, once};
        return id;
    }
};

#endif //EVENT_H
