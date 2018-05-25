#pragma once

#include "Types/Types.h"

namespace Kepler3D {

enum ShapeType : u32 { Sphere = 0, Box = 1, Capsule = 2, Cylinder = 3 };

class PhysicalObject;

class Shape {
public:
    const ShapeType mainType;
    PhysicalObject* owner;
    Vector3 position;
    Quaternion rotation;
    Quaternion inverseRotation;
    Vector3 scale;

    virtual Vector3 support(const Vector3& direction) = 0;

    PhysicalObject* getOwner() {
        return owner;
    }

    void setPosition(const Vector3& position) {
        this->position = position;
    }

    Vector3 getPosition() {
        return position;
    }

    void setRotation(const Quaternion& rotation) {
        this->rotation = rotation;
        this->inverseRotation = rotation.reciprocal();
    }

    Quaternion getRotation() {
        return rotation;
    }

    Matrix44 getTransform() {
        return Matrix44(position, rotation, scale);
    }



protected:
    Shape(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, PhysicalObject* physObjId, ShapeType thisType) :
        mainType(thisType), owner(physObjId), position(pivot), rotation(rot), scale(scl) {
            inverseRotation = rotation.reciprocal();
        }
};

} // Kepler3D
