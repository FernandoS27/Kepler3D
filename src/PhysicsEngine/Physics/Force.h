#pragma once

#include "PhysicsEngine/Physics/PhysicalObject.h"
#include "Types/Types.h"

namespace Kepler3D {

class Force {
public:
    virtual void affected(PhysicalObject& obj, bool& result) = 0;
    virtual void affected(PhysicalObject* objects, u32 numObjects, bool* result) = 0;

    virtual void apply(PhysicalObject& obj) = 0;
    virtual void apply(PhysicalObject* objects, u32 numObjects) = 0;
};

} // namespace Kepler3D
