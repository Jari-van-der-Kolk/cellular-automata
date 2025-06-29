//
// Created by Jari on 24/03/2025.
//

#ifndef TIMER_H
#define TIMER_H

#include <chrono>
#include <thread>
#include <functional>
#include <atomic>

class Timer {
public:
    Timer() : _execute(false) {}

    // Prevent copying
    Timer(const Timer&) = delete;
    Timer& operator=(const Timer&) = delete;

    ~Timer() {
        stop();
    }

    // Start the timer with the given interval (in milliseconds)
    // and the function to be called periodically.
    void start(int interval, std::function<void()> func) {
        if (_execute.load())
            stop();
        _execute.store(true);
        _thread = std::thread([this, interval, func]() {
            while (_execute.load()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(interval));
                // Check again if timer was stopped while waiting
                if (_execute.load())
                    func();
            }
        });
    }

    // Stop the timer.
    void stop() {
        _execute.store(false);
        if (_thread.joinable())
            _thread.join();
    }

private:
    std::atomic<bool> _execute;
    std::thread _thread;
};
#endif //TIMER_H