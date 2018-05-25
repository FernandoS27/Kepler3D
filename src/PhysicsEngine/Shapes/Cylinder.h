#pragma once

#include "Shape.h"

namespace Kepler3D {

namespace Shapes {

class Cylinder : public Shape {
public:
    Cylinder(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, PhysicalObject* physObjId, real radius, real length);
    real getRadius() { return radius; }
    real getLength() { return length; }
    Vector3 support(const Vector3& direction);

private:
    real radius;
    real length;
};

} // Shapes

} // Kepler3D
