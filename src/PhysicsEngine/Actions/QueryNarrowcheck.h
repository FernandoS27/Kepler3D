#pragma once

#include "PhysicsEngine/Collision/MPRCollider.h"
#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandQueryNarrowcheck : public PhysicsCommand {

public:
    CommandQueryNarrowcheck(PhysicsEngine* owner, uint32_t priority, Model* model, u32 start, u32 end)
        : PhysicsCommand(owner, priority, {Dependency::Broadphase}, {Dependency::Narrowphase}) {
        this->start = start;
        this->end = end;
        this->model = model;
    }

    void execute() {
        MPRCollider collider;
        PhysicalObject* objects;
        model->accessPhysicalObjects(&objects);
        std::unordered_vector<std::pair<u32, u32>, 64>* pairs = &model->broadphaseChecks;
        for (u32 j = start; j < end; j++) {
            PhysicalObject* a = &objects[std::get<0>((*pairs)[j])];
            PhysicalObject* b = &objects[std::get<1>((*pairs)[j])];
            Manifold m;
            Contact c;
            if (collider.penetration(*a, *b, c.penetration, c.position, c.normal)) {
                m.objA = a; m.objB = b;
                c.normal = -c.normal;
                m.insertContact(c);
                model->narrowphaseLock.lock();
                model->manifolds.push_back(m);
                model->narrowphaseLock.unlock();
            }
        }
    }

private:
    u32 start;
    u32 end;
    Model* model;
};

} // namespace Kepler3D
