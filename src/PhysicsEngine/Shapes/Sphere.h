#pragma once

#include "PhysicsEngine/Shapes/Shape.h"

namespace Kepler3D {

namespace Shapes {

class Sphere : public Shape {
public:
    Sphere(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, real radius);
    real getRadius() {
        return radius;
    }
    Vector3 support(const Vector3& direction);
    real getVolume();
    Matrix33 getInertiaTensor(real mass);

private:
    real radius;
};

} // namespace Shapes

} // namespace Kepler3D
