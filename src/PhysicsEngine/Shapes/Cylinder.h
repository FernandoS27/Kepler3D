#pragma once

#include "PhysicsEngine/Shapes/Shape.h"

namespace Kepler3D {

namespace Shapes {

class Cylinder : public Shape {
public:
    Cylinder(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, real radius,
             real length);
    real getRadius() {
        return radius;
    }
    real getLength() {
        return length;
    }
    Vector3 support(const Vector3& direction);
    real getVolume();
    Matrix33 getInertiaTensor(real mass);

private:
    real radius;
    real length;
};

} // namespace Shapes

} // namespace Kepler3D
