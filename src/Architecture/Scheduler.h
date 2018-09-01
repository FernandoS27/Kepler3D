#pragma once

#include <atomic>
#include <memory>
#include <vector>
#include <queue>

#include "Architecture/MasterWorker.h"
#include "Architecture/Worker.h"
#include "Types/Types.h"

namespace Kepler3D {

class Command;

class Scheduler {
public:
    //Scheduler();
    Scheduler(u32 cores = 0) {
        if (cores == 0)
            cores = std::thread::hardware_concurrency();
        running.store(false, std::memory_order_release);
        ended.store(false, std::memory_order_release);
        this->cores = Math::Max(1, Math::Min(static_cast<s32>(std::thread::hardware_concurrency()), static_cast<s32>(cores)));
    }
    ~Scheduler() { kill(); };

    void init();
    void run();
    void kill();
    bool idle() {
        return !running.load(std::memory_order_acquire);
    }
    bool terminated() {
        return ended.load(std::memory_order_acquire);
    }

    template <typename T, class... U>
    void queue(U&&... args) {
        u32 worker = pickWorker();
        workers[worker]->queue(std::make_unique<T>(std::forward<U>(args)...));
    }

    u32 dilluteWork(s32 min, s32 max, u32 workSize);

    template <typename T, class... U>
    void queueDillute(u32 workload, u32 workpile, U&&... args) {
        for (; workpile >= workload; workpile -= workload) {
            queue<T>(std::forward<U>(args)..., workpile - workload, workpile);
        }
        queue<T>(std::forward<U>(args)..., 0, workpile);
    }


private:
    std::atomic<bool> running; // acquire / release
    std::atomic<bool> ended;   // acquire / release
    std::vector<std::unique_ptr<std::thread>> threads;
    std::vector<std::unique_ptr<Worker>> workers;
    // std::queue<std::unique_ptr<Command>> pending;
    u32 cores;

    u32 pickWorker();

    friend class MasterWorker;

protected:
    bool canStop() const;
    void stop();
};

} // namespace Kepler3D
