#pragma once

#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandQueryNaiveBroadcheck : public PhysicsCommand {

public:
    CommandQueryNaiveBroadcheck(PhysicsEngine* owner, uint32_t priority, Model* model, u32 start, u32 end)
        : PhysicsCommand(owner, priority, {Dependency::None}, {Dependency::Broadphase}) {
        this->start = start;
        this->end = end;
        this->model = model;
    }

    void execute() {
        PhysicalObject* objects;
        model->accessPhysicalObjects(&objects);
        u32 numObjects = model->getPhysicalObjectsSize();
        auto& checks = model->broadphaseChecks;
        auto& lock = model->broadphaseLock;

        for (u32 j = start; j < end; j++) {

            const AABB& box = objects[j].getBoundingBox();
            bool b = objects[j].isStatic();
            for (u32 i = j; i < numObjects; i++) {
                if (b && objects[i].isStatic())
                    continue;
                if (box.intersects(objects[i].getBoundingBox())) {
                    lock.lock();
                    checks.emplace_back(j, i);
                    lock.unlock();
                }
            }
        }
    }

private:
    u32 start;
    u32 end;
    Model* model;
};

} // namespace Kepler3D
