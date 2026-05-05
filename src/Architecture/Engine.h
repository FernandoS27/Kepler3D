#pragma once

#include "Architecture/Scheduler.h"
#include "Types/Types.h"

namespace Kepler3D {

class Engine {
public:
    Engine(u32 cores = 0) : scheduler(cores), requirementSystem() {}
    virtual ~Engine() = default;

    Scheduler* getScheduler() {
        return &scheduler;
    }

    Postulationem* voteSystem() {
        return &requirementSystem;
    }

    virtual void start(){};

    void end() {
        requirementSystem.reset();
    }

protected:
    Scheduler scheduler;
    Postulationem requirementSystem;
};

} // namespace Kepler3D
