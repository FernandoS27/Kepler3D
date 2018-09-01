#pragma once

#include <memory>

#include "PhysicsEngine/Physics/PhysicalObject.h"

namespace Kepler3D {

// based on GoblinPhysics'
// https://github.com/chandlerprall/GoblinPhysics/blob/master/src/classes/Constraints/ConstraintRow.js
class FrictionConstraint : public Constraint {
public:
    FrictionConstraint(PhysicalObject* objA, PhysicalObject* objB, const Vector3& position,
                       const Vector3& normal)
        : Constraint(objA, objB, 2) {
        collisionPosition = position;
        collisionNormal = normal;
        real f1 = objA->getFriction();
        real f2 = objB->getFriction();
        friction = Math::SquareRoot(f1 * f2);
        }

    void update(real timeElapsed) {
        	auto& row1 = rows[0];
            auto& row2 = rows[1];

            Vector3 colPosRelA = collisionPosition - objA->getPosition();
            Vector3 colPosRelB = collisionPosition - objB->getPosition();

            Vector3 tangent, bitangent;
            collisionNormal.findOrthogonal(tangent, bitangent);
            if (objA->isStatic()) {
                real b[6] = {0.f};
                std::memcpy(row1.jacobian, b, sizeof(real) * 6);
                std::memcpy(row2.jacobian, b, sizeof(real) * 6);
            } else {
                row1.jacobian[0] = -tangent.x();
                row1.jacobian[1] = -tangent.y();
                row1.jacobian[2] = -tangent.z();

                Vector3 v = colPosRelA.cross(tangent);
                row1.jacobian[3] = -v.x();
                row1.jacobian[4] = -v.y();
                row1.jacobian[5] = -v.z();

                row2.jacobian[0] = -bitangent.x();
                row2.jacobian[1] = -bitangent.y();
                row2.jacobian[2] = -bitangent.z();

                Vector3 v2 = colPosRelA.cross(bitangent);
                row2.jacobian[3] = -v2.x();
                row2.jacobian[4] = -v2.y();
                row2.jacobian[5] = -v2.z();
            }

            if (objB->isStatic()) {
                real b[6] = {0.f};
                std::memcpy(row1.jacobian + 6, b, sizeof(real) * 6);
                std::memcpy(row2.jacobian + 6, b, sizeof(real) * 6);
            } else {
                row1.jacobian[6] = tangent.x();
                row1.jacobian[7] = tangent.y();
                row1.jacobian[8] = tangent.z();

                Vector3 v = colPosRelB.cross(tangent);
                row1.jacobian[9] = v.x();
                row1.jacobian[10] = v.y();
                row1.jacobian[11] = v.z();

                row2.jacobian[6] = bitangent.x();
                row2.jacobian[7] = bitangent.y();
                row2.jacobian[8] = bitangent.z();

                Vector3 v2 = colPosRelB.cross(bitangent);
                row2.jacobian[9] = v2.x();
                row2.jacobian[10] = v2.y();
                row2.jacobian[11] = v2.z();
            }

            (void) timeElapsed;

            real limit = friction * 10.f;
    		if ( limit < 0.f ) {
    			limit = 0.f;
    		}
    		row1.lowerLimit = -limit;
            row2.lowerLimit = -limit;
    		row1.upperLimit = limit;
            row2.upperLimit = limit;

    		row1.bias = 0;
            row2.bias = 0;
    }

private:
    Vector3 collisionPosition;
    Vector3 collisionNormal;
    real friction;
};

} // namespace Kepler3D
