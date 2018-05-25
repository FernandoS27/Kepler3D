#pragma once

#include "PhysicsEngine/Collision/Collider.h"

namespace Kepler3D {

class MinkowskiCollider : public Collider {
public:
    bool collide(PhysicalObject& s1, PhysicalObject& s2);

    bool penetration(PhysicalObject& s1, PhysicalObject& s2, real& penetration, Vector3& position, Vector3& direction);
};

} // Kepler3D
