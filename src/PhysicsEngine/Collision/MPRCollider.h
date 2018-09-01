#pragma once

#include "PhysicsEngine/Collision/Collider.h"

namespace Kepler3D {

// Minkowski Portal Refinement
class MPRCollider : public Collider {
public:
    bool collide(PhysicalObject& s1, PhysicalObject& s2);

    bool penetration(PhysicalObject& s1, PhysicalObject& s2, real& penetration, Vector3& position,
                     Vector3& direction);
};

} // namespace Kepler3D
