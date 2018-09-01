#pragma once

#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandUpdateObjects : public PhysicsCommand {
public:
    CommandUpdateObjects(PhysicsEngine* owner, uint32_t priority, PhysicalObject* objects, u32 start,
                      u32 end, real timePaced)
        : PhysicsCommand(owner, priority, {Dependency::None},
                         {Dependency::None}) {
        this->objects = objects;
        this->start = start;
        this->end = end;
        this->timePaced = timePaced;
    }

    void execute() {
        for (index = start; index < end; index++)
            objects[index].updateDerived();
    }

private:
    PhysicalObject* objects;
    uint32_t start, end;
    uint32_t index;
    float timePaced;
};

} // namespace Kepler3D
