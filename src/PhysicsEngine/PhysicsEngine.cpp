
#include "Architecture/Architecture.h"
#include "PhysicsEngine/Actions/Broadphase.h"
#include "PhysicsEngine/Actions/BroadphaseNaive.h"
#include "PhysicsEngine/Actions/ComputeManifolds.h"
#include "PhysicsEngine/Actions/ConstraintResolution.h"
#include "PhysicsEngine/Actions/ForceValidator.h"
#include "PhysicsEngine/Actions/Integrator.h"
#include "PhysicsEngine/Actions/Narrowphase.h"
#include "PhysicsEngine/Model.h"
#include "PhysicsEngine/PhysicsEngine.h"

namespace Kepler3D {


Model* PhysicsEngine::getModel() {
    return &model;
}

void PhysicsEngine::step(real deltaTime) {
    PhysicalObject* objs;
    model.accessPhysicalObjects(&objs);
    Force** forces;
    model.accessGlobalForces(&forces);
    u32 numObjs = model.getPhysicalObjectsSize();
    u32 numForces = model.getGlobalForcesSize();

    const u32 workSize = scheduler.dilluteWork(5, 2, numObjs);
    scheduler.queueDillute<CommandIntegrator>(workSize, numObjs, this, MEDIUM_PRIORITY, objs, deltaTime);
    scheduler.queueDillute<CommandForceApplyer>(workSize, numObjs, this, LOW_PRIORITY, forces, numForces, objs);
    scheduler.queue<CommandBroadphase>(this, MEDIUM_PRIORITY, objs, numObjs, &model);
    scheduler.queue<CommandNarrowphase>(this, MEDIUM_PRIORITY, &model);
    scheduler.queue<CommandComputeManifolds>(this, MEDIUM_PRIORITY, &model, deltaTime);
    scheduler.queue<CommandCondstraintResolution>(this, MEDIUM_PRIORITY, &model, deltaTime);
    scheduler.run();
}

void PhysicsEngine::start() {
    Engine::start();
    lock = true;
    scheduler.init();
}

void PhysicsEngine::end() {
    Engine::end();
    lock = false;
}

const u32 PhysicsEngine::LOW_PRIORITY = 20;
const u32 PhysicsEngine::MEDIUM_PRIORITY = 40;
const u32 PhysicsEngine::HIGH_PRIORITY = 60;

} // namespace Kepler3D
