#pragma once

#include <cstring>
#include <memory>
#include <utility>
#include "PhysicsEngine/Physics/Material.h"
#include "PhysicsEngine/Shapes/AABB.h"
#include "PhysicsEngine/Shapes/Shape.h"
#include "Types/Types.h"

namespace Kepler3D {

enum PhysicalState : u32 { STATE_MOTION = 1, STATE_DYNAMIC = 2 };

class PhysicalObject {
public:
    PhysicalObject() {
        this->material = nullptr;
        this->shape = nullptr;
    }

    PhysicalObject(Material* m, Shape* s, const Vector3& position, const Quaternion& rotation,
                   u32 flags)
        : linearVelocity(0.f, 0.f, 0.f), angularVelocity(0.f, 0.f, 0.f), forces(0.f, 0.f, 0.f),
          torques(0.f, 0.f, 0.f) {
        this->material = m;
        this->shape = s;
        this->position = position;
        this->rotation = rotation;
        states = flags;
        init();
        updateDerived();
        collided = false;
    }

    ~PhysicalObject() = default;

    void init() {
        real d = material->getDensity();
        setMass(shape->getMass(d));
        inertiaTensor = shape->getInertiaTensor(mass);
        inverseInertiaTensor = inertiaTensor.inverseMatrix();
    }

    void updateDerived() {
        inverseRotation = rotation.reciprocal();
        transform.transform(position, rotation);
        inverseTransform.transform(-position, inverseRotation);


        Matrix44 shapeTransform = transform * shape->getTransform();
        Matrix33 m1(shapeTransform);
        m1.inverse();
        Matrix33 m2 = m1.transposeMatrix();
        Matrix33 m3 = m1 * (inertiaTensor * m2);
        inverseInertiaTensor = m3.inverseMatrix();


        recalculateBounds();
        resetForcesImpulses();
        resetCollisionVelocities();
    }

    void collide(bool collision) {
        collided = collision;
    }

    bool hasCollide() {
        return collided;
    }

    void semiCollide(bool collision) {
        semiCollided = collision;
    }

    bool hasSemiCollide() {
        return semiCollided;
    }

    const Matrix44& getTransform() {
        return transform;
    }

    const Matrix44& getInverseTransform() {
        return inverseTransform;
    }

    inline bool isStatic() {
        return (states & PhysicalState::STATE_DYNAMIC) == 0;
    }

    Material* getMaterial() {
        return material;
    }

    Vector3 support(const Vector3& direction) {
        Vector3 v = inverseRotation.rotate(direction);
        return rotation.rotate(shape->support(v)) + position;
    }

    real getMass() {
        return mass;
    }

    real getInverseMass() {
        return inverseMass;
    }

    const Matrix33* getInertiaTensor() {
        return &inertiaTensor;
    }

    const Matrix33* getInverseInertiaTensor() {
        return &inverseInertiaTensor;
    }

    void setMass(real newMass) {
        mass = newMass;
        inverseMass = 1.f / newMass;
    }

    Vector3 getShapePosition() {
        return transform * shape->getPosition();
    }

    inline void setPosition(const Vector3& newPosition) {
        position = newPosition;
    }

    inline Vector3 getPosition() {
        return position;
    }

    inline void setRotation(const Quaternion& newRotation) {
        rotation = newRotation;
        inverseRotation = rotation.reciprocal();
    }

    inline Quaternion getRotation() {
        return rotation;
    }

    inline Quaternion getInverseRotation() {
        return inverseRotation;
    }

    inline void setLinearVelocity(const Vector3& newVelocity) {
        linearVelocity = newVelocity;
    }

    inline Vector3 getLinearVelocity() {
        return linearVelocity;
    }

    inline void setAngularVelocity(const Vector3& newVelocity) {
        angularVelocity = newVelocity;
    }

    inline Vector3 getAngularVelocity() {
        return angularVelocity;
    }

    inline void setPushVelocity(const Vector3& newVelocity) {
        pushVelocity = newVelocity;
    }

    inline Vector3 getPushVelocity() {
        return pushVelocity;
    }

    inline void setTurnVelocity(const Vector3& newVelocity) {
        turnVelocity = newVelocity;
    }

    inline Vector3 getTurnVelocity() {
        return turnVelocity;
    }

    inline void setForces(const Vector3& newForces) {
        forces = newForces;
    }

    inline Vector3 getForces() {
        return forces;
    }

    inline void setTorques(const Vector3& newTorques) {
        torques = newTorques;
    }

    inline Vector3 getTorques() {
        return torques;
    }

    inline real* getSolverImpulse() {
        return solverImpulse;
    }

    const AABB& getBoundingBox() {
        return aabb;
    }

    inline real getRestitution() {
        return material->getRestitution();
    }

    inline real getFriction() {
        return material->getFriction();
    }

private:
    Shape* shape;
    AABB aabb;
    Matrix44 transform;
    Matrix44 inverseTransform;
    real mass;
    real inverseMass;
    Matrix33 inertiaTensor;
    Matrix33 inverseInertiaTensor;
    Matrix33 inverseInertiaTensorFrame;
    u32 states;
    Material* material;
    Quaternion rotation;
    Quaternion inverseRotation;
    Vector3 position;
    Vector3 linearVelocity;
    Vector3 angularVelocity;
    Vector3 pushVelocity;
    Vector3 turnVelocity;
    Vector3 forces;
    Vector3 torques;
    real solverImpulse[6];
    bool collided;
    bool semiCollided;

    void recalculateBounds() {
        Vector3 a = support(Vector3(1.0f, 0.0f, 0.0f));
        Vector3 b = support(Vector3(0.0f, 1.0f, 0.0f));
        Vector3 c = support(Vector3(0.0f, 0.0f, 1.0f));
        Vector3 m1 = a.min(b).min(c);
        Vector3 m2 = a.max(b).max(c);

        // symmetric only
        a = support(Vector3(-1.0f, 0.0f, 0.0f));
        b = support(Vector3(0.0f, -1.0f, 0.0f));
        c = support(Vector3(0.0f, 0.0f, -1.0f));
        m1 = m1.min(a).min(b).min(c);
        m2 = m2.max(a).max(b).max(c);
        aabb.setMinBounds(m1);
        aabb.setMaxBounds(m2);
    }

    void resetForcesImpulses() {
        real q[6] = {0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
        std::memcpy(solverImpulse, q, sizeof(real) * 6);
        forces = Vector3(0.f, 0.f, 0.f);
        torques = Vector3(0.f, 0.f, 0.f);
    }

    void resetCollisionVelocities() {
        pushVelocity = Vector3(0.f, 0.f, 0.f);
        turnVelocity = Vector3(0.f, 0.f, 0.f);
    }
};

} // namespace Kepler3D
