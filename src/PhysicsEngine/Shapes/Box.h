#pragma once

#include "PhysicsEngine/Shapes/Shape.h"

namespace Kepler3D {

namespace Shapes {

class Box : public Shape {
public:
    Box(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, real width, real length,
        real height);
    real getLength() {
        return length;
    }
    real getWidth() {
        return width;
    }
    real getHeight() {
        return height;
    }
    Vector3 support(const Vector3& direction);
    real getVolume();
    Matrix33 getInertiaTensor(real mass);

private:
    float length;
    float width;
    float height;
};

} // namespace Shapes

} // namespace Kepler3D
