#pragma once

#include "Shape.h"

class Sphere : public Shape {
public:
    Sphere(Vector4 pivot, real radius)
    : Shape(pivot)
    {
        this->radius = radius;
    }

    real getRadius() { return radius; }

private:
    real radius;
};
