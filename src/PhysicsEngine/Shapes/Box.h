#pragma once

#include "PhysicsEngine/Shapes/Shape.h"

namespace Kepler3D {

namespace Shapes {

class Box : public Shape {
public:
    Box(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, PhysicalObject* physObjId, real width, real length, real height);
    real getLength() { return length; }
    real getWidth() { return width; }
    real getHeight() { return height; }
    Vector3 support(const Vector3& direction);

private:
    float length;
    float width;
    float height;
};

} // Shapes

} // Kepler3D
