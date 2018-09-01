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

    BoxFigure(Kepler3D::Material* material, float length, float width, float height, const glm::vec3& position) :
        PhysicalFigure(material) {
            this->length = length;
            this->width = width;
            this->height = height;
            Kepler3D::Vector3 posObj(position.x, position.y, position.z);
            Kepler3D::Vector3 pos(0.f,0.f,0.f);
            //Vector3 pivot(0.f,0.f,0.f);
            Kepler3D::Quaternion rot(0.f, 0.f, 0.f, 1.f);
            Kepler3D::Vector3 scale(1.f,1.f,1.f);
            //Kepler3D::Box b(pos, rot, scale, &obj, length, width, height);
            shape = std::make_unique<Kepler3D::Shapes::Box>(pos, rot, scale, length, height, width);
            shader = std::make_unique<Shader>("shaders/VSShape.glsl", "shaders/PSInitial.glsl", "shaders/GSBox.glsl");
            buildObject();
            obj.setPosition(posObj);
        }

    virtual void loadUniforms() {
        shader->setFloat("boxLength", length);
        shader->setFloat("boxWidth", width);
        shader->setFloat("boxHeight", height);
    }
};
