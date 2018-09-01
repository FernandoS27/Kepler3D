
#include "PhysicsEngine/Shapes/Sphere.h"

namespace Kepler3D {

namespace Shapes {

Sphere::Sphere(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, real radius)
    : Shape(pivot, rot, scl, ShapeType::Sphere) {
    this->radius = radius;
}

Vector3 Sphere::support(const Vector3& direction) {
    Vector3 v = inverseRotation.rotate(direction);
    Vector3 v2 = v * radius;
    return rotation.rotate(v2 * scale) + position;
}

real Sphere::getVolume() {
    return scaleVolume() * radius * radius * radius * Math::Pi * 4.f / 3.f;
}

Matrix33 Sphere::getInertiaTensor(real mass) {
    Matrix33 I;
    real s = 2 * mass * radius * radius / 5.f;
    I[0] = s;
    I[4] = s;
    I[8] = s;
    return I;
}

} // namespace Shapes

} // namespace Kepler3D
