#pragma once

#include "PhysicsEngine/Actions/QueryNarrowcheck.h"
#include "PhysicsEngine/Control/PhysicsCommand.h"
#include "PhysicsEngine/Actions/PrepareConstraints.h"

namespace Kepler3D {

class CommandComputeManifolds : public PhysicsCommand {

public:
    CommandComputeManifolds(PhysicsEngine* owner, uint32_t priority, Model* model, real timeDelta)
        : PhysicsCommand(owner, priority, {Dependency::Narrowphase},
                         {Dependency::ResolvedManifolds}) {
        this->model = model;
        this->timeDelta = timeDelta;
    }

    void execute() {
        auto& constraintsManager = model->accesConstraintsManager();
        PhysicalObject* objects;
        model->accessPhysicalObjects(&objects);
        u32 numObjects = model->getPhysicalObjectsSize();
        constraintsManager.resetConstraints();
        for (u32 i = 0; i < numObjects; i++)
            objects[i].collide(false);
        for (auto& m : model->manifolds) {
            m.objA->collide(true);
            m.objB->collide(true);
            for (auto& c : m.contactPoints) {
                constraintsManager.insertContactConstraint(m.objA, m.objB, c.position, c.normal,
                                                           c.penetration);
                constraintsManager.insertFrictionConstraint(m.objA, m.objB, c.position, c.normal);
            }
        }
        Scheduler* scheduler = owner->getScheduler();
        constraintsManager.rebuildIndexer();
        u32 workpile = constraintsManager.getNumConstraints();
        u32 workload = scheduler->dilluteWork(4, 1, workpile);
        scheduler->queueDillute<CommandPrepareConstraints>(workload, workpile, engine, PhysicsEngine::MEDIUM_PRIORITY, model, timeDelta);
    }

private:
    Model* model;
    real timeDelta;
};

} // namespace Kepler3D
