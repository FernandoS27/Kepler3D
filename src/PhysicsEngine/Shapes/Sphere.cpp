
#include "PhysicsEngine/Shapes/Sphere.h"

namespace Kepler3D {

namespace Shapes {

Sphere::Sphere(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, PhysicalObject* physObjId, real radius)
: Shape(pivot, rot, scl, physObjId, ShapeType::Sphere)
{
    this->radius = radius;
}

Vector3 Sphere::support(const Vector3& direction) {
    Vector3 v = inverseRotation.rotate(direction);
    Vector3 v2 = v * radius;
    return rotation.rotate(v2*scale) + position;
}

} // Shapes

} // Kepler3D
