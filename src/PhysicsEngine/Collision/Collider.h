#pragma once

#include "PhysicsEngine/Physics/PhysicalObject.h"

namespace Kepler3D {

class Collider {
public:
    virtual bool collide(PhysicalObject& s1, PhysicalObject& s2) = 0;

    virtual bool penetration(PhysicalObject& s1, PhysicalObject& s2, real& penetration,
                             Vector3& position, Vector3& direction) = 0;
};

} // namespace Kepler3D
