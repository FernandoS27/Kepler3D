#pragma once

#include "PhysicsEngine/Actions/QueryNarrowcheck.h"
#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandNarrowphase : public PhysicsCommand {

private:
    static bool compFunc(std::pair<u32, u32> p1, std::pair<u32, u32> p2) {
        if (std::get<0>(p1) == std::get<0>(p2))
            return (std::get<1>(p1) < std::get<1>(p2));
        return std::get<0>(p1) < std::get<0>(p2);
    }

    static void simplify(std::unordered_vector<std::pair<u32, u32>, 64>* checks) {
        u32 size = static_cast<u32>(checks->size());
        u32 jump = 0;
        std::pair<u32, u32> last = (*checks)[0];
        for (u32 i = 1; i < size; i++) {
            if ((*checks)[i] == last)
                jump++;
            else
                (*checks)[i - jump] = (*checks)[i];
        }
        checks->resize(size - jump);
    }

public:
    CommandNarrowphase(PhysicsEngine* owner, uint32_t priority, Model* model)
        : PhysicsCommand(owner, priority, {Dependency::Broadphase}, {Dependency::Narrowphase}) {
        this->model = model;
    }

    void execute() {
        std::unordered_vector<std::pair<u32, u32>, 64>* checks = &model->broadphaseChecks;
        Scheduler* scheduler = owner->getScheduler();

        if (checks->size() > 0) {
            std::sort(checks->begin(), checks->end(), compFunc);
            simplify(checks);
        }

        PhysicalObject* objects;
        model->accessPhysicalObjects(&objects);
        u32 numObjects = model->getPhysicalObjectsSize();
        for (u32 i = 0; i < numObjects; i++)
            objects[i].semiCollide(false);

        for(u32 i = 0; i < checks->size(); i++)
        {
            objects[std::get<0>((*checks)[i])].semiCollide(true);
            objects[std::get<1>((*checks)[i])].semiCollide(true);
        }

        model->manifolds.clear();

        u32 workload = scheduler->dilluteWork(4, 0, static_cast<u32>(checks->size()));
        u32 workpile = static_cast<u32>(checks->size());
        scheduler->queueDillute<CommandQueryNarrowcheck>(workload, workpile, engine, PhysicsEngine::MEDIUM_PRIORITY, model);

    }

private:
    Model* model;
};

} // namespace Kepler3D
