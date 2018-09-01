
#include "PhysicsEngine/Shapes/Box.h"

namespace Kepler3D {

namespace Shapes {

Box::Box(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, real width, real length,
         real height)
    : Shape(pivot, rot, scl, ShapeType::Box) {
    this->width = width;
    this->length = length;
    this->height = height;
}

Vector3 Box::support(const Vector3& direction) {
    Vector3 v = inverseRotation.rotate(direction);
    Vector3 v2 = Vector3(0.5f * width * Math::Sign(v.x()), 0.5f * height * Math::Sign(v.y()),
                         0.5f * length * Math::Sign(v.z()));
    return rotation.rotate(v2 * scale) + position;
}

real Box::getVolume() {
    return scaleVolume() * width * length * height;
}

Matrix33 Box::getInertiaTensor(real mass) {
    Matrix33 I;
    real w = width * width;
    real l = length * length;
    real h = height * height;
    I[0] = mass * (h + l) / 12.f;
    I[4] = mass * (w + l) / 12.f;
    I[8] = mass * (h + w) / 12.f;
    return I;
}

} // namespace Shapes

} // namespace Kepler3D
