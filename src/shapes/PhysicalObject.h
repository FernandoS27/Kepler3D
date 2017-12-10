
#pragma once

enum int PhysicalState {
    STATE_MOTION = 1; STATE_DYNAMIC = 2; STATE_LINEAR_REPOSE = 4; STATE_ANGULAR_REPOSE = 8;
};

class PhysicalObject {
public:
    PhysicalObject(float mass, float friction, bool dynamic) {
        this->mass = mass;
        this->friction = friction;
        this->linearMomemtum = 0f;
        this->angularMomemtum = 0f;
        states = 0x0 | STATE_LINEAR_REPOSE | STATE_ANGULAR_REPOSE;
        if (dynamic) {
            states |= STATE_DYNAMIC;
        }
    }

    ~PhysicalObject() = default;

private:
    float mass;
    float friction;
    float linearMomemtum;
    float angularMomemtum;
    int states;
};
