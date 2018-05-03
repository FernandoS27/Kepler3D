
#include "Architecture/Scheduler.h"
#include "Common/ThreadUtils.h"

Scheduler::Scheduler() : queueGuard() {
    running.store(false, std::memory_order_release);
    ended.store(false, std::memory_order_release);
}

void Scheduler::init() {
    running.store(false, std::memory_order_release);
    ended.store(false, std::memory_order_release);
    int cores = std::thread::hardware_concurrency() - 1;
    workloadCounters.reserve(cores);
    for (int i = 0; i < cores; i++) {
        workers.emplace_back(i, this);
        threads.emplace_back([] { workers[i].run() });
        workloadCounters[i] = 0;
    }
}

void Scheduler::run() {
    running.store(true, std::memory_order_release);
    while (running.load(std::memory_order_acquire)) {
        queueGuard.lock();
        while (!pending.empty()) {
            auto cmd = std::move(pending.front());
            pending.pop();
            assignCommand(std::move(cmd));
        }
        bool stopRunning = true;
        for (int i = 0; i < cores; i++)
          stopRunning = stopRunning & (workers[i].getWorkload() == 0);
        if (stopRunning)
          running.store(false, std::memory_order_release);
        queueGuard.unlock();
    }
}

void Scheduler::kill() {
  running.store(false, std::memory_order_release);
  ended.store(true, std::memory_order_release);
  for (int i = 0; i < cores; i++)
      threads[i].join();
}

void Scheduler::queue(unique_ptr<Command> cmd) {
    queueGuard.lock();
    pending.push(std::move(cmd));
    queueGuard.unlock();
}

void Scheduler::assignCommand(unique_ptr<Command> cmd) {
  u32 worker = pickWorker();
  workers[worker].queue(std::move(cmd));
}

u32 Scheduler::pickWorker() {
    u32 worker = 0;
    u32 workload = 0x7FFFFFFF;
    for (w : workers) {
        u32 workload2 = w.getWorkload();
        if (workload2 < workload) {
            worker = w.getId();
            workload = workload2;
        }
    }
    return worker;
}
