
#include "Architecture/Scheduler.h"

namespace Kepler3D {


void Scheduler::init() {
    running.store(false, std::memory_order_release);
    ended.store(false, std::memory_order_release);
    workers.push_back(std::make_unique<MasterWorker>(0, this));
    for (u32 i = 1; i < cores; i++) {
        workers.push_back(std::make_unique<Worker>(i, this));
        threads.push_back(
            std::make_unique<std::thread>([](Worker* w) { w->run(); }, workers[i].get()));
        //threads.back()->detach();
    }
}

void Scheduler::run() {
    running.store(true, std::memory_order_release);
    workers[0]->run(); // Master Worker
}

bool Scheduler::canStop() const {
    bool stopRunning = true;
    for (u32 i = 0; stopRunning & (i < cores); i++)
        stopRunning = stopRunning & (workers[i]->getWorkload() == 0);
    return stopRunning;
}

void Scheduler::stop() {
    running.store(false, std::memory_order_release);
}

#include <system_error>

void Scheduler::kill() {
    running.store(false, std::memory_order_release);
    ended.store(true, std::memory_order_release);
    u32 i;
    for (i = 0; i < cores - 1; i++)
        try {
            if (threads[i]->joinable())
                threads[i]->join();
        } catch (const std::system_error& e) {}
    workers.clear();
    threads.clear();
}


u32 Scheduler::dilluteWork(s32 min, s32 max, u32 workSize) {
    u32 p = Math::Max(max, Math::Min(min, static_cast<s32>(Math::Log2(static_cast<real>(workSize / cores)))));
    return 1 << p;
}

u32 Scheduler::pickWorker() {
    u32 worker = 0;
    u32 workload = 0x7FFFFFFF;
    for (u32 i = 0; i < workers.size(); i++) {
        u32 workload2 = workers[i]->getWorkload();
        if (workload2 < workload) {
            worker = workers[i]->getId();
            workload = workload2;
        }
    }
    return worker;
}

} // namespace Kepler3D
