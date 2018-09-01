
#include "PhysicsEngine/Dynamics/Constraint.h"
#include "PhysicsEngine/Dynamics/ConstraintsManager.h"
// based on GoblinPhysics'
// https://github.com/chandlerprall/GoblinPhysics/blob/master/src/classes/Constraints/ConstraintRow.js

namespace Kepler3D {

Constraint::Constraint(PhysicalObject* objectA, PhysicalObject* objectB, u32 numRows) : rows(numRows) {
    objA = objectA;
    objB = objectB;
    //manager = &cm;
    //rows = cm.newRows(numRows);
    this->numRows = numRows;
    for (u32 i = 0; i < numRows; i++)
        rows[i].parent = this;
    breakingThreshold = 0.f;
    active = true;
}

Constraint::~Constraint() {
    //manager->deleteRow(rows, numRows);
}

void Constraint::Row::computeDerivedMass() {
    if (!parent->objA->isStatic()) {
        real invMass = parent->objA->getInverseMass();
        derivedMass[0] = jacobian[0] * invMass;
        derivedMass[1] = jacobian[1] * invMass;
        derivedMass[2] = jacobian[2] * invMass;

        const Matrix33* inertiaTensor = parent->objA->getInverseInertiaTensor();
        Vector3 v(jacobian[3], jacobian[4], jacobian[5]);
        Vector3 tmp = (*inertiaTensor) * v;
        derivedMass[3] = tmp.x();
        derivedMass[4] = tmp.y();
        derivedMass[5] = tmp.z();
    } else {
        for (u32 i = 0; i < 6; i++)
            derivedMass[i] = 0.f;
    }

    if (!parent->objB->isStatic()) {
        real invMass = parent->objB->getInverseMass();
        derivedMass[6] = jacobian[6] * invMass;
        derivedMass[7] = jacobian[7] * invMass;
        derivedMass[8] = jacobian[8] * invMass;

        const Matrix33* inertiaTensor = parent->objB->getInverseInertiaTensor();
        Vector3 v(jacobian[9], jacobian[10], jacobian[11]);
        Vector3 tmp = (*inertiaTensor) * v;
        derivedMass[9] = tmp.x();
        derivedMass[10] = tmp.y();
        derivedMass[11] = tmp.z();
    } else {
        for (u32 i = 6; i < 12; i++)
            derivedMass[i] = 0.f;
    }
}

void Constraint::Row::computeEffectiveMass() {
    real r = 0.f;
    for (u32 i = 0; i < 12; i++)
        r += jacobian[i] * derivedMass[i];
    effectiveMass = r;
}

void Constraint::Row::computeEta(real timeDelta) {
    real invTimeDelta = 1.f / timeDelta;
    real etaRow[12];
    u32 start = 6;
    u32 end = 6;
    for (u32 i = 0; i < 12; i++)
        etaRow[i] = 0.f;
    if (!parent->objA->isStatic()) {
        real invMass = parent->objA->getInverseMass();
        Vector3 v = parent->objA->getLinearVelocity();
        Vector3 f = parent->objA->getForces();
        Vector3 tmp = (v + f * invMass) * invTimeDelta;
        etaRow[0] = tmp.x();
        etaRow[1] = tmp.y();
        etaRow[2] = tmp.z();
        Vector3 a = parent->objA->getAngularVelocity();
        Vector3 t = parent->objA->getTorques();
        const Matrix33* inverseInertiaTensor = parent->objA->getInverseInertiaTensor();
        tmp = ((*inverseInertiaTensor) * t + a) * invTimeDelta;
        etaRow[3] = tmp.x();
        etaRow[4] = tmp.y();
        etaRow[5] = tmp.z();
        start = 0;
    }

    if (!parent->objB->isStatic()) {
        real invMass = parent->objB->getInverseMass();
        Vector3 v = parent->objB->getLinearVelocity();
        Vector3 f = parent->objB->getForces();
        Vector3 tmp = (v + f * invMass) * invTimeDelta;
        etaRow[6] = tmp.x();
        etaRow[7] = tmp.y();
        etaRow[8] = tmp.z();
        Vector3 a = parent->objB->getAngularVelocity();
        Vector3 t = parent->objB->getTorques();
        const Matrix33* inverseInertiaTensor = parent->objB->getInverseInertiaTensor();
        tmp = ((*inverseInertiaTensor) * t + a) * invTimeDelta;
        etaRow[9] = tmp.x();
        etaRow[10] = tmp.y();
        etaRow[11] = tmp.z();
        end = 12;
    }
    real jdotv = 0.f;
    for (u32 i = start; i < end; i++)
        jdotv += jacobian[i] * etaRow[i];

    eta = bias * invTimeDelta - jdotv;
}

} // namespace Kepler3D
