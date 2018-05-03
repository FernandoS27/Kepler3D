#pragma once

#include <thread>
#include <queue>

class Command;
bool cmdCompare(std::unique_ptr<Command> cmd, std::unique_ptr<Command> cmd2) {
    return cmd.get()->priority < cmd.get()->priority;
}

class Scheduler;

class Worker {

public:
    Worker(u32 id, Scheduler* owner) {}
    void queue(std::unique_ptr<Command> cmd);
    void run();
    u32 getWorkload();

private:
    using worklist =
        std::priority_queue<std::unique_ptr<Command>, std::vector<std::unique_ptr<Command>>,
                            std::less<cmdCompare>>;
    worklist outerWorkList;
    worklist rotationA;
    worklist rotationB;
    worklist* innerWorkList;
    worklist* backWorklist;

    SpinLock queueGuard;
    const u32 id;
    std::atomic<u32> workload;
    Scheduler* owner;

    bool processPendingCommands();
    bool processCommands();
};
