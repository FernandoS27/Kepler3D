#pragma once

#include <PhysicsEngine/Physics/Force.h>

class DragForce : public Kepler3D::Force {

public:
    DragForce(float drag) {
        dragTime = 1.f / drag;
    }

    void affected(Kepler3D::PhysicalObject& obj, bool& result) {
        (void)(obj);
        result = true;
    }

    void affected(Kepler3D::PhysicalObject* objects, Kepler3D::u32 numObjects, bool* result) {
        (void)(objects);
        for (Kepler3D::u32 i = 0; i < numObjects; i++)
            result[i] = true;
    }

    void apply(Kepler3D::PhysicalObject& obj) {
        Kepler3D::Vector3 v = obj.getLinearVelocity() * -dragTime;
        Kepler3D::Vector3 w = obj.getAngularVelocity() * -dragTime;
        obj.setForces(obj.getForces() + v);
        obj.setTorques(obj.getTorques() + w);
    }

    void apply(Kepler3D::PhysicalObject* objects, Kepler3D::u32 numObjects) {
        for (Kepler3D::u32 i = 0; i < numObjects; i++) {

            Kepler3D::Vector3 v = objects[i].getLinearVelocity() * -dragTime;
            Kepler3D::Vector3 w = objects[i].getAngularVelocity() * -dragTime;
            objects[i].setForces(objects[i].getForces() + v);
            objects[i].setTorques(objects[i].getTorques() + w);
        }
    }

private:
    float dragTime;
};
