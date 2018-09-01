#pragma once

#include <cstring>
#include <Types/Vector3.h>
#include <Types/Quaternion.h>
#include "physical_figure.h"
#include <PhysicsEngine/Shapes/Sphere.h>

class SphereFigure : public PhysicalFigure {
public:
    float radius;

    SphereFigure(Kepler3D::Material* material, float radius, const glm::vec3& position) :
        PhysicalFigure(material) {
            this->radius = radius;
            Kepler3D::Vector3 posObj(position.x, position.y, position.z);
            Kepler3D::Vector3 pos(0.f,0.f,0.f);
            //Vector3 pivot(0.f,0.f,0.f);
            Kepler3D::Quaternion rot(0.f, 0.f, 0.f, 1.f);
            Kepler3D::Vector3 scale(1.f,1.f,1.f);
            shape = std::make_unique<Kepler3D::Shapes::Sphere>(pos, rot, scale, radius);
            shader = std::make_unique<Shader>("shaders/VSShape.glsl", "shaders/PSInitial.glsl", "shaders/GSSphere.glsl");
            buildObject();
            obj.setPosition(posObj);
        }

    virtual void loadUniforms() {
        shader->setFloat("sphereRadius", radius);
    }
};
