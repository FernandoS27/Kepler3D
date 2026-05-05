#pragma once

#include <memory>
#include <vector>

#include "PhysicsEngine/Physics/PhysicalObject.h"

namespace Kepler3D {
// based on GoblinPhysics'
// https://github.com/chandlerprall/GoblinPhysics/blob/master/src/classes/Constraints/ConstraintRow.js
class ConstraintsManager;
class Constraint {
public:
    class Row {
    public:
        Constraint* parent;
        real jacobian[12];
        real derivedMass[12];
        real effectiveMass;
        real lowerLimit;
        real upperLimit;
        real bias;
        real multiplier;
        real multiplierCache;
        real eta;

        void computeDerivedMass();
        void computeEffectiveMass();
        void computeEta(real timeDelta);
    };

    Constraint(PhysicalObject* objectA, PhysicalObject* objectB, u32 numRows);
    virtual ~Constraint();
    Constraint(const Constraint& c) = default;
    PhysicalObject* objA;
    PhysicalObject* objB;
    std::vector<Row> rows;
    Vector3 lastImpulse;
    u32 numRows;
    real breakingThreshold;
    bool active;
    ConstraintsManager* manager;

    virtual void update(real timeElapsed) = 0;
};

} // namespace Kepler3D
