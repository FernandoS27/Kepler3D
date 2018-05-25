#pragma once

#include "PhysicsEngine/Shapes/Shape.h"

namespace Kepler3D {

enum PhysicalState : u32 {
    STATE_MOTION = 1, STATE_DYNAMIC = 2, STATE_LINEAR_REPOSE = 4
};

class PhysicalObject {
public:
    PhysicalObject(float mass, float friction, bool dynamic) {
        this->mass = mass;
        this->friction = friction;
        states = 0x0 | STATE_LINEAR_REPOSE;
        if (dynamic) {
            states |= STATE_DYNAMIC;
        }
    }

    ~PhysicalObject() = default;

    void updateTransform() {
        transform.transform(position, rotation);
        inverseTransform.transform(-position, rotation.reciprocal()); //transform.inverseMatrix();
    }

    u32 states;
    real friction;
    real mass;
    real inverseMass;
    Vector3 position;
    Quaternion rotation;
    Vector3 prevPosition;
    Matrix44 transform;
    Matrix44 inverseTransform;
    Vector3 velocity;
    Vector3 forces;
    Shape* shape;

    Vector3 support(const Vector3& direction) {
        return shape->support(direction);
    }

};

} // Kepler3D
