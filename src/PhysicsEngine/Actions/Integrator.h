#pragma once

#include "PhysicsEngine/Actions/UpdateObjects.h"
#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandIntegrator : public PhysicsCommand {
public:
    CommandIntegrator(PhysicsEngine* owner, uint32_t priority, PhysicalObject* objects,
                      real timePaced, u32 start, u32 end)
        : PhysicsCommand(owner, priority, {Dependency::ResolveConstraints},
                         {Dependency::Integrate}) {
        this->objects = objects;
        this->start = start;
        this->end = end;
        this->timePaced = timePaced;
    }

    inline void integrate(float dt) {
        // Euler symplicit integrator.
        PhysicalObject* obj = &objects[index];
        float c = obj->getInverseMass() * dt;
        obj->setLinearVelocity(obj->getForces() * c + obj->getLinearVelocity());
        Vector3 angV = (*obj->getInverseInertiaTensor()) * obj->getTorques() * dt;
        obj->setAngularVelocity(angV + obj->getAngularVelocity());
        obj->setPosition(obj->getLinearVelocity() * dt + obj->getPosition());
        Vector3 v = obj->getAngularVelocity();

        Quaternion r = obj->getRotation();
        r.addScaledVector(v, dt);
        obj->setRotation(r);
    }

    void execute() {
        Scheduler* scheduler = owner->getScheduler();
        float dt = timePaced;
        for (index = start; index < end; index++)
            if (!objects[index].isStatic())
                integrate(dt);
        scheduler->queue<CommandUpdateObjects>(engine, PhysicsEngine::MEDIUM_PRIORITY, objects, start, end, dt);
    }

private:
    PhysicalObject* objects;
    uint32_t start, end;
    uint32_t index;
    float timePaced;
};

} // namespace Kepler3D
