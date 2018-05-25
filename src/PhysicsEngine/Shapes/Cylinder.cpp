#include "PhysicsEngine/Shapes/Cylinder.h"

namespace Kepler3D {

namespace Shapes {

Cylinder::Cylinder(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, PhysicalObject* physObjId, real radius, real length)
: Shape(pivot, rot, scl, physObjId, ShapeType::Cylinder)
{
    this->radius = radius;
    this->length = length;
}

Vector3 Cylinder::support(const Vector3& direction) {
    Vector3 v = inverseRotation.rotate(direction);
    Vector3 v2 = Vector3(radius * v.x(), 0.5 * length * Math::Sign(v.y()), radius * v.z());
    return rotation.rotate(v2*scale) + position;
}

} // Shapes

} // Kepler3D
