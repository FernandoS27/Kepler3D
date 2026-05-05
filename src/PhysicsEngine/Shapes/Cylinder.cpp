#include "PhysicsEngine/Shapes/Cylinder.h"

namespace Kepler3D {

namespace Shapes {

Cylinder::Cylinder(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, real radius,
                   real length)
    : Shape(pivot, rot, scl, ShapeType::Cylinder) {
    this->radius = radius;
    this->length = length;
}

Vector3 Cylinder::support(const Vector3& direction) {
    Vector3 v = inverseRotation.rotate(direction);
    Vector3 v2 = Vector3(radius * v.x(), 0.5f * length * Math::Sign(v.y()), radius * v.z());
    return rotation.rotate(v2 * scale) + position;
}

real Cylinder::getVolume() {
    return scaleVolume() * radius * radius * length * Math::Pi;
}

Matrix33 Cylinder::getInertiaTensor(real mass) {
    Matrix33 I;
    real r = radius * radius;
    real l = length * length;
    real s = mass * (3 * r + l) / 12.f;
    I[0] = s;
    I[4] = mass * r / 2.f;
    I[8] = s;
    return I;
}

} // namespace Shapes

} // namespace Kepler3D
