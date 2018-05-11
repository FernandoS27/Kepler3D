#pragma once

#include "Architecture/Worker.h"

class MasterWorker : public Worker {

public:
    MasterWorker(u32 genid, Scheduler* owner) : Worker(genid, owner) {};
    ~MasterWorker() = default;
    void run();
};
