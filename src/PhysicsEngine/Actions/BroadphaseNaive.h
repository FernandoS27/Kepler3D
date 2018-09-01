#pragma once

#include "PhysicsEngine/Actions/QueryNaiveBroadcheck.h"
#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandBroadphaseNaive : public PhysicsCommand {

public:
    CommandBroadphaseNaive(PhysicsEngine* owner, uint32_t priority, PhysicalObject* objects,
                      u32 numObjects, Model* model)
        : PhysicsCommand(owner, priority, {Dependency::None}, {Dependency::Broadphase}) {
        this->objects = objects;
        this->numObjects = numObjects;
        this->model = model;
    }

    void execute() {
        Scheduler* scheduler = owner->getScheduler();
        auto& pairs = model->broadphaseChecks;
        pairs.clear();
        u32 workload = scheduler->dilluteWork(5, 2, numObjects);
        u32 workpile = numObjects;
        scheduler->queueDillute<CommandQueryNaiveBroadcheck>(workload, workpile, engine, PhysicsEngine::MEDIUM_PRIORITY, model);
    }

private:
    u32 numObjects;
    PhysicalObject* objects;
    Model* model;
};

} // namespace Kepler3D
