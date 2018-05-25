#pragma once

#include <PhysicsEngine/Physics/PhysicalObject.h>
#include <PhysicsEngine/Shapes/Shape.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>
#include "shader.h"
#include <cstring>
#include <memory>
#include <iostream>
#include <Types/Vector3.h>


class PhysicalFigure {
public:
    Kepler3D::PhysicalObject obj;
    std::unique_ptr<Kepler3D::Shape> shape;
    std::unique_ptr<Shader> shader;
    glm::vec4 baseColor;

    PhysicalFigure() : obj(0.f, 0.f, true) {
        baseColor = glm::vec4(0.0f,0.5f,1.0f,1.0f);
    }

    void changeColor(const glm::vec4 newColor) {
        baseColor = newColor;
    }

    void translate(const glm::vec3& move) {
        Kepler3D::Vector3 pos(move.x, move.y, move.z);
        shape->position += pos;
    }

    void rotate(const glm::vec3& move) {
        Kepler3D::Quaternion q = Kepler3D::Quaternion::fromEulerAngles(move.x, move.y, move.z);
        shape->setRotation(q);
    }

    void scale(const glm::vec3& move) {
        Kepler3D::Vector3 scl(move.x, move.y, move.z);
        shape->scale = scl;
    }

    virtual void loadUniforms() = 0;

    void render(const glm::mat4& projection, const glm::mat4& view) {
        shader->use();
        glm::mat4 mv;
        std::memcpy(glm::value_ptr(mv), &obj.transform, sizeof(float)*4*4);
        glm::mat4 sv;
        auto shapeT = shape->getTransform();
        std::memcpy(glm::value_ptr(sv), &shapeT, sizeof(float)*4*4);
        shader->setMat4("ProjectionMatrix", projection);
        shader->setMat4("ViewMatrix", view);
        shader->setMat4("ModelMatrix", glm::transpose(mv));
        shader->setMat4("ShapeMatrix", glm::transpose(sv));

        this->loadUniforms();

        shader->setVec4("baseColor", baseColor);

        shader->use();
        glDrawArrays(GL_POINTS, 0, 4);
    }
};
