#pragma once

#include "Types/Types.h"

#include "PhysicsEngine/Shapes/AABB.h"

namespace Kepler3D {

enum ShapeType : u32 { Sphere = 0, Box = 1, Capsule = 2, Cylinder = 3, ConvexHull = 4, Quantity };

class PhysicalObject;

class Shape {
public:
    virtual ~Shape() = default;
    virtual Vector3 support(const Vector3& direction) = 0;

    virtual real getVolume() = 0;

    virtual Matrix33 getInertiaTensor(real mass) = 0;

    real getMass(real density) {
        return getVolume() * density;
    }
    // virtual real momentOfInertia(real mass) = 0;

    ShapeType getType() {
        return mainType;
    }

    Vector3 getPosition() {
        return position;
    }

    void setPosition(const Vector3& newPosition) {
        position = newPosition;
        updateTransform();
    }

    Vector3 getScale() {
        return scale;
    }

    void setScale(const Vector3& newScale) {
        scale = newScale;
        updateTransform();
    }

    Quaternion getRotation() {
        return rotation;
    }

    void setRotation(const Quaternion& newRotation) {
        rotation = newRotation;
        inverseRotation = rotation.reciprocal();
        updateTransform();
    }

    const Matrix44& getTransform() {
        return transform;
    }

    const Matrix44& getInverseTransform() {
        return inverseTransform;
    }

protected:
    const ShapeType mainType;
    Vector3 position;
    Quaternion rotation;
    Quaternion inverseRotation;
    Vector3 scale;
    Matrix44 transform;
    Matrix44 inverseTransform;

    real scaleVolume() {
        return scale.x() * scale.y() * scale.z();
    }

    void updateTransform() {
        transform.transform(position, rotation, scale);
        inverseTransform.transform(-position, inverseRotation, Vector3(1.f / scale.x(), 1.f / scale.y(), 1.f / scale.z()));
    }

    Shape(const Vector3& pivot, const Quaternion& rot, const Vector3& scl, ShapeType thisType)
        : mainType(thisType), position(pivot), rotation(rot), scale(scl) {
        inverseRotation = rot.reciprocal();
        updateTransform();
    }
};

} // namespace Kepler3D
