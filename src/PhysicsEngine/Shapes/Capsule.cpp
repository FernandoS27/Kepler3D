#include "PhysicsEngine/Shapes/Capsule.h"

namespace Kepler3D {

namespace Shapes {

Capsule::Capsule(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, PhysicalObject* physObjId, real radius, real length)
: Shape(pivot, rot, scl, physObjId, ShapeType::Capsule)
{
    this->radius = radius;
    this->length = length;
}

Vector3 Capsule::support(const Vector3& direction) {
    Vector3 v = inverseRotation.rotate(direction);
    Vector3 v2 = v * radius + Vector3(0.0f, 0.5 * length * Math::Sign(v.y()), 0.0f);
    return rotation.rotate(v2*scale) + position;
}

} // Shapes

} // Kepler3D
