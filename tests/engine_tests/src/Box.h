#pragma once

#include <PhysicsEngine/Physics/Material.h>
#include <PhysicsEngine/Physics/PhysicalObject.h>
#include <PhysicsEngine/PhysicsEngine.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>
#include "BoxGeometry.h"
#include "Light.h"

class Box {
public:
    Box(Kepler3D::PhysicsEngine& engine, Kepler3D::u32 materialId,
        Kepler3D::Transform& shapeTransform, Kepler3D::Transform& objectTransform, float length,
        float height, float width, bool isStatic, const glm::vec4& color) {
        Kepler3D::Model* model = engine.getModel();
        Kepler3D::ShapesManager& shapeManager = model->accesShapesManager();
        Kepler3D::u32 shapeId = shapeManager.insertBox(length, width, height, shapeTransform);
        objId = model->insertPhysicalObject(shapeId, materialId, objectTransform, isStatic);
        shape = shapeManager.getShape(objId);
        this->width = width;
        this->length = length;
        this->height = height;
        this->color = color;
    }

    void render(Kepler3D::PhysicsEngine& engine, const glm::mat4& projection, const glm::mat4& view,
                const Light& light, bool debug) {
        auto& geometry = BoxGeometry::getInstance();
        static glm::vec4 blue(0.f, 0.f, 1.f, 1.f);
        static glm::vec4 red(1.f, 0.f, 0.f, 1.f);
        static glm::vec4 orange(1.f, 0.5f, 0.f, 1.f);
        Kepler3D::Model* model = engine.getModel();
        auto* obj = model->getPhysicalObject(objId);
        glm::vec4* pickedColor = &color;
        if (debug && !obj->isStatic()) {
            if (obj->hasSemiCollide()) {
                if (obj->hasCollide())
                    pickedColor = &red;
                else
                    pickedColor = &orange;
            } else
                pickedColor = &blue;
        }
        geometry.render(projection, view, light, obj->getTransform(), shape->getTransform(), length,
                        width, height, *pickedColor);
    }

    void renderBoundingBox(Kepler3D::PhysicsEngine& engine, const glm::mat4& projection,
                           const glm::mat4& view, const Light& light) {
        auto& geometry = BoxGeometry::getInstance();
        Kepler3D::Model* model = engine.getModel();
        static glm::vec4 green(0.0f, 1.0f, 0.0f, 1.0f);
        auto* obj = model->getPhysicalObject(objId);
        auto& aabb = obj->getBoundingBox();
        Kepler3D::Vector3 v = aabb.getMaxBounds() - aabb.getMinBounds();
        Kepler3D::Matrix44 m = Kepler3D::Matrix44::identity();
        Kepler3D::Matrix44 p;
        float l = v.x();
        float h = v.y();
        float w = v.z();
        p.transform(obj->getPosition(), Kepler3D::Quaternion(0.f, 0.f, 0.f, 1.f));
        geometry.render(projection, view, light, p, m, l, w, h, green);
    }

private:
    Kepler3D::u32 objId;
    Kepler3D::Shape* shape;
    glm::vec4 color;
    float width;
    float length;
    float height;
};
