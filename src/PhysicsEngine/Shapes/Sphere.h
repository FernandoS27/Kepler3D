#pragma once

#include "Shape.h"

namespace Kepler3D {

namespace Shapes {

class Sphere : public Shape {
public:
    Sphere(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, PhysicalObject* physObjId, real radius);
    real getRadius() { return radius; }
    Vector3 support(const Vector3& direction);

private:
    real radius;
};

} // Shapes

} // Kepler3D
