#include "Architecture/Scheduler.h"
#include "Architecture/Worker.h"

Worker::Worker(u32 genid, Scheduler* owner) : id(genid), queueGuard() {
    this->owner = owner;
    this->workload.store(0, std::memory_order_release);
}

void Worker::queue(std::unique_ptr<Command> cmd) {
    queueGuard.lock();
    outerWorkList.push(std::move(cmd));
    workload.fetch_add(1, std::memory_order_release);
    queueGuard.unlock();
}

void Worker::run() {
    while (!owner->ended()) {
        std::this_thread::yield(); // OS yield
        while (owner->running()) {
            processPendingCommands();
            while (processCommands())
                thread_pause();
            thread_pause(); // Spin yield
        }
    }
}

u32 Worker::getWorkload() {
    return workload.load(std::memory_order_consume);
}

void Worker::processPendingCommands() {
    while (!innerWorkList->empty()) {
        auto command = std::move(innerWorkList->top());
        innerWorkList->pop();
        if (command.ready()) {
            command.execute();
            workload.fetch_sub(1, std::memory_order_release);
        } else
            backWorklist->push(std::move(command));
    }
    auto tmp = innerWorklist;
    innerWorklist = backWorklist;
    backWorklist = tmp;
}

bool Worker::processCommands() {
    queueGuard.lock();
    bool result = !outerWorkList.empty();
    if (result) {
        auto command = std::move(outerWorkList.top());
        outerWorkList.pop();
        queueGuard.unlock();
        if (command.ready()) {
            command.execute();
            workload.fetch_sub(1, std::memory_order_release);
        } else
            innerWorkList->push(std::move(command));
    } else
        queueGuard.unlock();
    return result;
}
