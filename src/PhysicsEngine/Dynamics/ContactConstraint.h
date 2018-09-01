#pragma once

#include <memory>

#include "PhysicsEngine/Dynamics/Constraint.h"
#include "PhysicsEngine/Physics/PhysicalObject.h"

namespace Kepler3D {

const real baumgarteCoef = 0.3f;
// based on GoblinPhysics'
// https://github.com/chandlerprall/GoblinPhysics/blob/master/src/classes/Constraints/ContactConstraint.js
class ContactConstraint : public Constraint {
public:
    ContactConstraint(PhysicalObject* objA, PhysicalObject* objB, const Vector3& position,
                       const Vector3& normal, real penetration)
        : Constraint(objA, objB, (u32)1) {
        collisionPosition = position;
        collisionNormal = normal;
        this->penetration = penetration;
        real r1 = objA->getRestitution();
        real r2 = objB->getRestitution();
        restitutionCoef = Math::SquareRoot(r1 * r2);
        rows[0].lowerLimit = 0.f;
        rows[0].upperLimit = Math::PositiveInfinity;
        collisionPosA = objA->getInverseTransform() * (position - objA->getPosition() +
                                                          normal * penetration);
        collisionPosB = objB->getInverseTransform() * (position - objB->getPosition() -
                                                          normal * penetration);
    }

    ContactConstraint(const ContactConstraint& c) = default;

    void update(real timeElapsed) {
        auto& row = rows[0];

        if (objA->isStatic()) {
            row.jacobian[0] = 0.f;
            row.jacobian[1] = 0.f;
            row.jacobian[2] = 0.f;
            row.jacobian[3] = 0.f;
            row.jacobian[4] = 0.f;
            row.jacobian[5] = 0.f;
        } else {
            row.jacobian[0] = -collisionNormal.x();
            row.jacobian[1] = -collisionNormal.y();
            row.jacobian[2] = -collisionNormal.z();

            Vector3 v = collisionPosition - objA->getPosition();
            Vector3 v2 = v.cross(collisionNormal);
            row.jacobian[3] = -v2.x();
            row.jacobian[4] = -v2.y();
            row.jacobian[5] = -v2.z();
        }

        if (objB->isStatic()) {
            row.jacobian[6] = 0.f;
            row.jacobian[7] = 0.f;
            row.jacobian[8] = 0.f;
            row.jacobian[9] = 0.f;
            row.jacobian[10] = 0.f;
            row.jacobian[11] = 0.f;
        } else {
            row.jacobian[6] = collisionNormal.x();
            row.jacobian[7] = collisionNormal.y();
            row.jacobian[8] = collisionNormal.z();

            Vector3 v = collisionPosition - objB->getPosition();
            Vector3 v2 = v.cross(collisionNormal);
            row.jacobian[9] = v2.x();
            row.jacobian[10] = v2.y();
            row.jacobian[11] = v2.z();
        }

        (void)(timeElapsed);
        // Apply penetration error.
        row.bias = 0.f;
        // Apply restitution
        Vector3 velocity = Vector3(0.f,0.f,0.f);
        if (!objA->isStatic())
            velocity = objA->getLinearVelocity() + collisionPosA.cross(objA->getAngularVelocity());
        if (!objB->isStatic())
            velocity = velocity - objB->getLinearVelocity() - collisionPosB.cross(objB->getAngularVelocity());
        real restitution = (collisionNormal.dot(velocity)) * restitutionCoef;
        row.bias += restitution;
    }

    real getPenetration() {
        return penetration;
    }

private:
    Vector3 collisionPosition;
    Vector3 collisionNormal;
    Vector3 collisionPosA;
    Vector3 collisionPosB;
    real penetration;
    real restitutionCoef;
};

} // namespace Kepler3D
