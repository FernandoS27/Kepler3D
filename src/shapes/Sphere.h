#pragma once

#include "PhysicalObject.h"

class Sphere : public PhysicalObject {
public:
    Sphere(float mass, float friction, bool dynamic, vector4 pivot, float radius) {
        PhysicalObject::PhysicalObject(mass, friction, dynamic, pivot);
        this->radius = radius;
    }

private:
    float radius;
}
