#pragma once

#include <thread>
#include <queue>
#include <memory>

#include "Architecture/Command.h"
#include "Common/ThreadUtils.h"
#include "Types/Types.h"

namespace Kepler3D {

class Scheduler;

class Worker {

public:
    Worker(u32 genid, Scheduler* owner);
    virtual ~Worker() = default;
    void queue(std::unique_ptr<Command> cmd);
    virtual void run();
    u32 getWorkload();
    u32 getId() {
        return id;
    }

private:
    const u32 id;
    using worklist = std::priority_queue<std::unique_ptr<Command>,
                                         std::vector<std::unique_ptr<Command>>, Command::Compare>;
    worklist outerWorkList;
    worklist rotationA;
    worklist rotationB;
    worklist* innerWorkList;
    worklist* backWorkList;
    SpinLock queueGuard;
    std::atomic<u32> workload;

protected:
    Scheduler* owner;

    void processPendingCommands();
    bool processCommands();
};

} // Kepler3D
