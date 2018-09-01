
#include "PhysicsEngine/Shapes/ConvexHull.h"

namespace Kepler3D {

namespace Shapes {

ConvexHull::ConvexHull(const Vector3& pivot, const Quaternion& rot, const Vector3& scl,
                       std::vector<Vector3>& points)
    : Shape(pivot, rot, scl, ShapeType::ConvexHull) {
    this->points = points;
}

Vector3 ConvexHull::support(const Vector3& direction) {
    Vector3 v = inverseRotation.rotate(direction);
    Vector3 vs = points[0];
    real mDot = vs.dot(v);
    for (u32 i = 1; i < points.size(); i++) {
        real sDot = points[i].dot(v);
        if (sDot > mDot) {
            vs = points[i];
            mDot = sDot;
        }
    }
    return rotation.rotate(vs * scale) + position;
}

real ConvexHull::getVolume() {
    // Unimplemented
    return scaleVolume();
}

Matrix33 ConvexHull::getInertiaTensor(real mass) {
    Matrix33 m;
    return m * mass;
}

} // namespace Shapes

} // namespace Kepler3D
