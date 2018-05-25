#pragma once

#include "Architecture/Scheduler.h"
#include "Types/Types.h"

namespace Kepler3D {

class Engine {
public:
    Engine() : scheduler(), requirementSystem() {
    }

    Scheduler* getScheduler() {
        return &scheduler;
    }

    Postulationem* voteSystem() {
      return &requirementSystem;
    }

    virtual void start() {};

    void end() {
      requirementSystem.reset();
    }

private:
    Scheduler scheduler;
    Postulationem requirementSystem;
};

} // Kepler3D
