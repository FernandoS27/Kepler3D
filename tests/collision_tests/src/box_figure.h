#pragma once

#include <cstring>
#include <Types/Vector3.h>
#include <Types/Quaternion.h>
#include "physical_figure.h"
#include <PhysicsEngine/Shapes/Box.h>

class BoxFigure : public PhysicalFigure {
public:
    float length;
    float width;
    float height;

    BoxFigure(float length, float width, float height, const glm::vec3& position) :
        PhysicalFigure() {
            this->length = length;
            this->width = width;
            this->height = height;
            Kepler3D::Vector3 pos(position.x, position.y, position.z);
            obj.position = Kepler3D::Vector3(0.0f, 0.0f, 0.0f);
            obj.updateTransform();
            //Vector3 pivot(0.f,0.f,0.f);
            Kepler3D::Quaternion rot(0.f, 0.f, 0.f, 1.f);
            Kepler3D::Vector3 scale(1.f,1.f,1.f);
            //Kepler3D::Box b(pos, rot, scale, &obj, length, width, height);
            shape = std::make_unique<Kepler3D::Shapes::Box>(pos, rot, scale, &obj, length, width, height);
            obj.shape = shape.get();
            shader = std::make_unique<Shader>("shaders/VSShape.glsl", "shaders/PSInitial.glsl", "shaders/GSBox.glsl");
        }

    virtual void loadUniforms() {
        shader->setFloat("boxLength", length);
        shader->setFloat("boxWidth", width);
        shader->setFloat("boxHeight", height);
    }
};
