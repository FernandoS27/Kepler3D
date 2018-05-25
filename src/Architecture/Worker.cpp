#include "Architecture/Scheduler.h"
#include "Architecture/Worker.h"

namespace Kepler3D {

Worker::Worker(u32 genid, Scheduler* owner)
    : id(genid), outerWorkList(), rotationA(), rotationB(), queueGuard() {
    this->owner = owner;
    this->workload.store(0, std::memory_order_release);
    this->innerWorkList = &rotationA;
    this->backWorkList = &rotationB;
}

void Worker::queue(std::unique_ptr<Command> cmd) {
    workload.fetch_add(1, std::memory_order_release);
    queueGuard.lock();
    outerWorkList.push(std::move(cmd));
    queueGuard.unlock();
}

void Worker::run() {
    while (!owner->terminated()) {
        std::this_thread::yield(); // OS yield
        while (!owner->idle()) {
            processPendingCommands();
            while (processCommands())
                ;
            thread_pause(); // Spin yield
        }
    }
}

u32 Worker::getWorkload() {
    return workload.load(std::memory_order_consume);
}

void Worker::processPendingCommands() {
    while (!innerWorkList->empty()) {
        // ugly hack to move the top element.
        std::unique_ptr<Command> command =
            std::move(const_cast<std::unique_ptr<Command>&>(innerWorkList->top()));
        innerWorkList->pop();
        if (command->ready()) {
            command->execute();
            workload.fetch_sub(1, std::memory_order_release);
        } else
            backWorkList->push(std::move(command));
    }
    auto tmp = innerWorkList;
    innerWorkList = backWorkList;
    backWorkList = tmp;
}

bool Worker::processCommands() {
    queueGuard.lock();
    bool result = !outerWorkList.empty();
    if (result) {
        // ugly hack to move the top element.
        std::unique_ptr<Command> command(
            std::move(const_cast<std::unique_ptr<Command>&>(outerWorkList.top())));
        outerWorkList.pop();
        queueGuard.unlock();
        if (command->ready()) {
            command->execute();
            workload.fetch_sub(1, std::memory_order_release);
        } else
            innerWorkList->push(std::move(command));
    } else
        queueGuard.unlock();
    return result;
}

} // Kepler3D
