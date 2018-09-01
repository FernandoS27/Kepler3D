#pragma once

#include "Architecture/Worker.h"

namespace Kepler3D {

class MasterWorker : public Worker {

public:
    MasterWorker(u32 genid, Scheduler* owner) : Worker(genid, owner){};
    ~MasterWorker() = default;
    void run();
};

} // namespace Kepler3D
