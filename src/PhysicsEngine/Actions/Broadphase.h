#pragma once

#include "PhysicsEngine/Actions/QueryBroadcheck.h"
#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandBroadphase : public PhysicsCommand {

public:
    CommandBroadphase(PhysicsEngine* owner, uint32_t priority, PhysicalObject* objects,
                      u32 numObjects, Model* model)
        : PhysicsCommand(owner, priority, {Dependency::None}, {Dependency::Broadphase}) {
        this->objects = objects;
        this->numObjects = numObjects;
        this->model = model;
    }

    void execute() {
        BHTree<u32>* tree = &model->broadphaseTree;
        std::unordered_map<u32, s32>* map = &model->broadphaseProxyMap;
        tree->clear();
        Scheduler* scheduler = owner->getScheduler();
        for (u32 i = 0; i < numObjects; i++)
            (*map)[i] = tree->createProxy(objects[i].getBoundingBox(), i);
        auto& checks = model->broadphaseChecks;
        checks.clear();
        u32 workload = scheduler->dilluteWork(5, 2, numObjects);
        u32 workpile = numObjects;
        scheduler->queueDillute<CommandQueryBroadcheck>(workload, workpile, engine, PhysicsEngine::MEDIUM_PRIORITY, model);
    }

private:
    u32 numObjects;
    PhysicalObject* objects;
    Model* model;
};

} // namespace Kepler3D
