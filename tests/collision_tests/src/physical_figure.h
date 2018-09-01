#pragma once

#include <PhysicsEngine/Physics/Material.h>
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
    Kepler3D::Material* material;
    std::unique_ptr<Kepler3D::Shape> shape;
    std::unique_ptr<Shader> shader;
    static std::unique_ptr<Shader> boundsShader;
    glm::vec4 baseColor;

    PhysicalFigure(Kepler3D::Material* material) {
        this->material = material;
        baseColor = glm::vec4(0.0f,0.5f,1.0f,1.0f);
        if (boundsShader == nullptr)
            boundsShader = std::make_unique<Shader>("shaders/VSShape.glsl", "shaders/PSInitial.glsl", "shaders/GSBounds.glsl");
    }

    void buildObject() {
        Kepler3D::Shape* s = shape.get();
        auto v = Kepler3D::Vector3(0.f, 0.f, 0.f);
        auto q = Kepler3D::Quaternion(0.f, 0.f, 0.f, 1.f);
        new (&obj) Kepler3D::PhysicalObject(material, s, v, q, static_cast<Kepler3D::u32>(0));
        obj.updateDerived();
    }

    void changeColor(const glm::vec4 newColor) {
        baseColor = newColor;
    }

    void translate(const glm::vec3& move) {
        Kepler3D::Vector3 pos(move.x, move.y, move.z);
        obj.setPosition(obj.getPosition() + pos);
        obj.updateDerived();
    }

    void rotate(const glm::vec3& move) {
        Kepler3D::Quaternion q = Kepler3D::Quaternion::fromEulerAngles(move.x, move.y, move.z);
        obj.setRotation(q);
        obj.updateDerived();
    }

    void scale(const glm::vec3& move) {
        Kepler3D::Vector3 scl(move.x, move.y, move.z);
        shape->setScale(scl);
    }

    virtual void loadUniforms() = 0;

    void render(const glm::mat4& projection, const glm::mat4& view) {
        shader->use();
        glm::mat4 mv;
        std::memcpy(glm::value_ptr(mv), &obj.getTransform(), sizeof(float)*4*4);
        glm::mat4 sv;
        auto shapeT = shape->getTransform();
        std::memcpy(glm::value_ptr(sv), &shapeT, sizeof(float)*4*4);
        shader->setMat4("ProjectionMatrix", projection);
        shader->setMat4("ViewMatrix", view);
        shader->setMat4("ModelMatrix", glm::transpose(mv));
        shader->setMat4("ShapeMatrix", glm::transpose(sv));

        this->loadUniforms();

        shader->setVec4("baseColor", baseColor);
        glDrawArrays(GL_POINTS, 0, 4);
    }

    void renderBounds(const glm::mat4& projection, const glm::mat4& view) {
        boundsShader->use();
        glm::mat4 mv;
        Kepler3D::Matrix44 m = Kepler3D::Matrix44::identity();
        //m.transform(obj.getPosition(), Kepler3D::Quaternion(0.f, 0.f, 0.f, 1.f));
        std::memcpy(glm::value_ptr(mv), &m, sizeof(float)*4*4);
        boundsShader->setMat4("ProjectionMatrix", projection);
        boundsShader->setMat4("ViewMatrix", view);
        boundsShader->setMat4("ModelMatrix", glm::transpose(mv));
        Kepler3D::Vector3 min = obj.getBoundingBox().getMinBounds();
        Kepler3D::Vector3 max = obj.getBoundingBox().getMaxBounds();
        glm::vec4 min2, max2;
        std::memcpy(glm::value_ptr(min2), &min, sizeof(float)*4);
        std::memcpy(glm::value_ptr(max2), &max, sizeof(float)*4);
        boundsShader->setVec4("MinBounds", min2);
        boundsShader->setVec4("MaxBounds", max2);
        boundsShader->setVec4("baseColor", glm::vec4(0.0f, 1.0f, 0.0f, 1.0f));

        glDrawArrays(GL_POINTS, 0, 4);
    }

};

std::unique_ptr<Shader> PhysicalFigure::boundsShader;
