#include "PhysicsEngine/Shapes/Capsule.h"

namespace Kepler3D {

namespace Shapes {

Capsule::Capsule(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, real radius,
                 real length)
    : Shape(pivot, rot, scl, ShapeType::Capsule) {
    this->radius = radius;
    this->length = length;
}

Vector3 Capsule::support(const Vector3& direction) {
    Vector3 v = inverseRotation.rotate(direction);
    Vector3 v2 = v * radius + Vector3(0.0f, 0.5f * length * Math::Sign(v.y()), 0.0f);
    return rotation.rotate(v2 * scale) + position;
}

real Capsule::getVolume() {
    return scaleVolume() * radius * radius * Math::Pi * (radius * 4.f / 3.f + length);
}

Matrix33 Capsule::getInertiaTensor(real mass) {
    Matrix33 m;
    real r = radius * radius;
    real s = mass * Math::Pi * r * length;
    real s2 = s * r / 4.f;
    real z = mass * r * Math::Pi * length * length * length / 12.f;
    m[0] = z + s2;
    m[4] = s;
    m[8] = z + s2;
    return m;
}

} // namespace Shapes

} // namespace Kepler3D
