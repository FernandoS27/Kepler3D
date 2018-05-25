#pragma once

#include <atomic>
#include <vector>
#include <memory>

#include "Architecture/MasterWorker.h"
#include "Architecture/Worker.h"
#include "Types/Types.h"

namespace Kepler3D {

class Command;

class Scheduler {
public:
    Scheduler();
    Scheduler(u32 cores);
    ~Scheduler() {
        kill();
    }

    void init();
    void run();
    void kill();
    bool idle() {
        return !running.load(std::memory_order_acquire);
    }
    bool terminated() {
        return ended.load(std::memory_order_acquire);
    }
    void queue(std::unique_ptr<Command> cmd);

private:
    std::atomic<bool> running; // acquire / release
    std::atomic<bool> ended;   // acquire / release
    std::vector<std::unique_ptr<std::thread>> threads;
    std::vector<std::unique_ptr<Worker>> workers;
    //std::queue<std::unique_ptr<Command>> pending;
    u32 cores;

    u32 pickWorker();

    friend class MasterWorker;

protected:
    bool canStop() const;
    void stop();
};

} // Kepler3D
