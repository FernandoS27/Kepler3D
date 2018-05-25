
#include "PhysicsEngine/Shapes/Box.h"

namespace Kepler3D {

namespace Shapes {

Box::Box(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, PhysicalObject* physObjId, real width, real length, real height)
: Shape(pivot, rot, scl, physObjId, ShapeType::Box)
{
    this->width = width;
    this->length = length;
    this->height = height;
}

Vector3 Box::support(const Vector3& direction) {
    Vector3 v = inverseRotation.rotate(direction);
    Vector3 v2 = Vector3(   0.5f*width*Math::Sign(direction.x()),
                            0.5f*length*Math::Sign(direction.y()),
                            0.5f*height*Math::Sign(direction.z()));
    return rotation.rotate(v2*scale) + position;
}

} // Shapes

} // Kepler3D
