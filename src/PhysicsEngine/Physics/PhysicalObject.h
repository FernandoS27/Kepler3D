
#pragma once

enum int PhysicalState {
    STATE_MOTION = 1; STATE_DYNAMIC = 2; STATE_LINEAR_REPOSE = 4;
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

    int states;
    float friction;
    float damping;
    float mass;
    float inverseMass;
    Vector3 position;
    Vector3 prevPosition;
    Vector3 velocity;
    Vector3 forces;
private:

};
