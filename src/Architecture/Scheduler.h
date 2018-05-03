#pragma once

#include <atomic>
#include <vector>

#include "Architecture/Worker.h"

class Command;

class Scheduler {
public:
    Scheduler();
    ~Scheduler() {kill()};

    void init();
    void run();
    void kill();
    bool idle() { return !running.load(std::memory_order_acquire); }
    void queue(unique_ptr<Command> cmd)

private:
    std::atomic<bool> running; // acquire / release
    std::atomic<bool> ended;   // acquire / release
    std::vector<std::thread> threads;
    std::vector<Worker> workers;
    std::queue<unique_ptr<Command>> pending;
    SpinLock queueGuard;

    u32 pickWorker();
    void assignCommand(unique_ptr<Command> cmd);
};
