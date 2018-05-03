#pragma once

#include "PhysicalObject.h"

class Box : public PhysicalObject {
public:
    Box(float mass, float friction, bool dynamic, vector4 pivot, float length, float width,
        float height) {
        PhysicalObject::PhysicalObject(mass, friction, dynamic, pivot);
        this->length = length;
        this->width = width;
        this->height = height;
    }

private:
    float length;
    float width;
    float height;
}
