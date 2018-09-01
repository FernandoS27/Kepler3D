#pragma once

#include "PhysicsEngine/Shapes/Shape.h"
#include <vector>

namespace Kepler3D {

namespace Shapes {

class ConvexHull : public Shape {
public:
    ConvexHull(const Vector3& pivot, const Quaternion& rot, const Vector3& scl,
               std::vector<Vector3>& points);
    Vector3 getPoint(u32 index) {
        return points[index];
    }
    Vector3 support(const Vector3& direction);
    real getVolume();
    Matrix33 getInertiaTensor(real mass);

private:
    std::vector<Vector3> points;
};

} // namespace Shapes

} // namespace Kepler3D
