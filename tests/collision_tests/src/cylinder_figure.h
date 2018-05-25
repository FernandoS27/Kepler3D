#pragma once

#include <cstring>
#include <Types/Vector3.h>
#include <Types/Quaternion.h>
#include "physical_figure.h"
#include <PhysicsEngine/Shapes/Cylinder.h>

class CylinderFigure : public PhysicalFigure {
public:
    float radius;
    float length;

    CylinderFigure(float radius, float length, const glm::vec3& position) :
        PhysicalFigure() {
            this->radius = radius;
            this->length = length;
            Kepler3D::Vector3 pos(position.x, position.y, position.z);
            obj.position = Kepler3D::Vector3(0.0f, 0.0f, 0.0f);
            obj.updateTransform();
            //Vector3 pivot(0.f,0.f,0.f);
            Kepler3D::Quaternion rot(0.f, 0.f, 0.f, 1.f);
            Kepler3D::Vector3 scale(1.f,1.f,1.f);
            shape = std::make_unique<Kepler3D::Shapes::Cylinder>(pos, rot, scale, &obj, radius, length);
            obj.shape = shape.get();
            shader = std::make_unique<Shader>("shaders/VSShape.glsl", "shaders/PSInitial.glsl", "shaders/GSCylinder.glsl");
        }

    virtual void loadUniforms() {
        shader->setFloat("cylinderRadius", radius);
        shader->setFloat("cylinderLength", length);
    }
};
