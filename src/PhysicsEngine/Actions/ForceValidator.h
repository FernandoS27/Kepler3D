#pragma once

#include <memory>
#include <vector>
#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandForceApplyer : public PhysicsCommand {

public:
    CommandForceApplyer(PhysicsEngine* owner, uint32_t priority, Force** forces, u32 numForces,
                        PhysicalObject* objects, u32 start, u32 end)
        : PhysicsCommand(owner, priority, {Dependency::None}, {Dependency::ApplyForces}) {
        this->forces = forces;
        this->numForces = numForces;
        this->objects = objects;
        this->start = start;
        this->end = end;
    }

    void execute() {
        for (u32 f = 0; f < numForces; f++) {
            u32 length = end - start;
            PhysicalObject* arr = objects + start;
            auto tmp = std::make_unique<bool[]>(length);
            forces[f]->affected(arr, length, tmp.get());
            for (u32 index = 0; index < length; index++)
                if (tmp[index])
                    forces[f]->apply(arr[index]);
        }
    }

private:
    Force** forces;
    u32 numForces;
    PhysicalObject* objects;
    u32 start, end;
};

} // namespace Kepler3D
