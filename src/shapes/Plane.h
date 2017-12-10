#pragma once

#include "PhysicalObject.h"

class Plane : public PhysicalObject {
public:
    Plane(float mass, float friction, bool dynamic, vector4 pivot, vector4 normal) {
        PhysicalObject::PhysicalObject(mass, friction, dynamic, pivot);
        this->normal = normal;
    }

private:
    vector4 normal;
}
