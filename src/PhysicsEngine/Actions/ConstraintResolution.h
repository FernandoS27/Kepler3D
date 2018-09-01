#pragma once

#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandCondstraintResolution : public PhysicsCommand {

public:
    CommandCondstraintResolution(PhysicsEngine* owner, uint32_t priority, Model* model,
                                 real timeElapsed)
        : PhysicsCommand(owner, priority, {Dependency::ApplyForces, Dependency::ResolvedManifolds, Dependency::PrepareConstraints},
                         {Dependency::ResolveConstraints}) {
        this->model = model;
        this->timeDelta = timeElapsed;
    }

    void execute() {
        auto& constraintsManager = model->accesConstraintsManager();
        Constraint** constraints = constraintsManager.getAllConstraints();
        u32 numConstraints = constraintsManager.getNumConstraints();

        // Solve penetrations.
        MemoryPool<ContactConstraint, 256>& contactConstraints =
            constraintsManager.accessContactConstraints();
        for (u32 iteration = 0; iteration < penetrationsMaxIterations; iteration++) {
            real maxImpulse = 0;
            for (u32 i = 0; i < contactConstraints.size(); i++) {
                auto& constraint = contactConstraints[i];
                auto& row = constraint.rows[0];

                real jdot = 0;
                if (!constraint.objA->isStatic()) {
                    const Vector3 jA(row.jacobian[0], row.jacobian[1], row.jacobian[2]);
                    const Vector3 jB(row.jacobian[3], row.jacobian[4], row.jacobian[5]);
                    jdot += (jA.dot(constraint.objA->getPushVelocity()) +
                             jB.dot(constraint.objA->getTurnVelocity()));
                }
                if (!constraint.objB->isStatic()) {
                    const Vector3 jA(row.jacobian[6], row.jacobian[7], row.jacobian[8]);
                    const Vector3 jB(row.jacobian[9], row.jacobian[10], row.jacobian[11]);
                    jdot += (jA.dot(constraint.objB->getPushVelocity()) +
                             jB.dot(constraint.objB->getTurnVelocity()));
                }

                real deltaLambda;
                if (row.effectiveMass != 0.f)
                    deltaLambda = (constraint.getPenetration() - jdot) / row.effectiveMass;
                else
                    deltaLambda = 0.f;
                real cache = row.multiplier;
                row.multiplier =
                    Math::Max(row.lowerLimit, Math::Min(cache + deltaLambda, row.upperLimit));
                deltaLambda = row.multiplier - cache;
                maxImpulse = Math::Max(maxImpulse, deltaLambda);

                if (!constraint.objA->isStatic()) {
                    const Vector3 d1(row.derivedMass[0], row.derivedMass[1], row.derivedMass[2]);
                    const Vector3 d2(row.derivedMass[3], row.derivedMass[4], row.derivedMass[5]);
                    constraint.objA->setPushVelocity(constraint.objA->getPushVelocity() +
                                                     d1 * deltaLambda);
                    constraint.objA->setTurnVelocity(constraint.objA->getTurnVelocity() +
                                                     d2 * deltaLambda);
                }
                if (!constraint.objB->isStatic()) {
                    const Vector3 d1(row.derivedMass[6], row.derivedMass[7], row.derivedMass[8]);
                    const Vector3 d2(row.derivedMass[9], row.derivedMass[10], row.derivedMass[11]);
                    constraint.objB->setPushVelocity(constraint.objB->getPushVelocity() +
                                                     d1 * deltaLambda);
                    constraint.objB->setTurnVelocity(constraint.objB->getTurnVelocity() +
                                                     d2 * deltaLambda);
                }
            }

            if (maxImpulse >= -maxImpulsePenetrationThresshold && maxImpulse <= maxImpulsePenetrationThresshold) {
                break;
            }
        }

        // Apply position/rotation solver
        for (u32 i = 0; i < contactConstraints.size(); i++) {
            auto& constraint = contactConstraints[i];
            auto& row = constraint.rows[0];

            if (!constraint.objA->isStatic()) {
                const Vector3 jA(row.jacobian[0], row.jacobian[1], row.jacobian[2]);
                const Vector3 jB(row.jacobian[3], row.jacobian[4], row.jacobian[5]);
                real invmass = constraint.objA->getInverseMass();
                constraint.objA->setPosition(constraint.objA->getPosition() +
                                             jA * invmass * row.multiplier * relaxation);

                Vector3 j2 = (*constraint.objA->getInverseInertiaTensor()) * jB;
                Quaternion q = constraint.objA->getRotation();
                q.addScaledVector(j2, (row.multiplier * relaxation));
                constraint.objA->setRotation(q);

            }

            if (!constraint.objB->isStatic()) {
                const Vector3 jA(row.jacobian[6], row.jacobian[7], row.jacobian[8]);
                const Vector3 jB(row.jacobian[9], row.jacobian[10], row.jacobian[11]);
                real invmass = constraint.objB->getInverseMass();
                constraint.objB->setPosition(constraint.objB->getPosition() +
                                             jA * invmass * row.multiplier * relaxation);

                Vector3 j2 = (*constraint.objB->getInverseInertiaTensor()) * jB;
                Quaternion q = constraint.objB->getRotation();
                q.addScaledVector(j2, (row.multiplier * relaxation));
                constraint.objB->setRotation(q);

            }

            row.multiplier = 0.f;
        }

        // Warm starting
        for (u32 i = 0; i < numConstraints; i++) {
            auto& constraint = (*constraints[i]);

            for (u32 j = 0; j < constraint.numRows; j++) {
                auto& row = constraint.rows[j];
                real warmth = row.multiplierCache * warmstartingFactor;
                row.multiplier = warmth;

                if (!constraint.objA->isStatic()) {
                    real* solverImpulse = constraint.objA->getSolverImpulse();
                    for (u32 k = 0; k < 6; k++)
                        solverImpulse[k] += warmth * row.derivedMass[k];
                }
                if (!constraint.objB->isStatic()) {
                    real* solverImpulse = constraint.objB->getSolverImpulse();
                    for (u32 k = 6; k < 12; k++)
                        solverImpulse[k - 6] += warmth * row.derivedMass[k];
                }
            }
        }

        // Solve Constraints
        for (u32 iteration = 0; iteration < maxIterations; iteration++) {
            real maxImpulse = 0;
            for (u32 i = 0; i < numConstraints; i++) {
                auto& constraint = (*constraints[i]);
                auto numRows = constraint.numRows;

                for (u32 j = 0; j < numRows; j++) {
                    auto& row = constraint.rows[j];

                    real jdot = 0.f;
                    if (!constraint.objA->isStatic()) {
                        real* solverImpulse = constraint.objA->getSolverImpulse();
                        for (u32 k = 0; k < 6; k++)
                            jdot += row.jacobian[k] * solverImpulse[k];
                    }
                    if (!constraint.objB->isStatic()) {
                        real* solverImpulse = constraint.objB->getSolverImpulse();
                        for (u32 k = 6; k < 12; k++)
                            jdot += row.jacobian[k] * solverImpulse[k - 6];
                    }

                    real deltaLambda;
                    if (row.effectiveMass != 0.f)
                        deltaLambda = ((row.eta - jdot) / row.effectiveMass);
                    else
                        deltaLambda = 0.f;

                    real cache = row.multiplier;
                    real multiplierTarget = cache + deltaLambda;

                    // successive over-relaxation
                    multiplierTarget = sorWeight * multiplierTarget + (1.f - sorWeight) * cache;

                    // Clamp to row constraints
                    row.multiplier =
                        Math::Max(row.lowerLimit, Math::Min(multiplierTarget, row.upperLimit));

                    // Find final `deltaLambda`
                    deltaLambda = row.multiplier - cache;

                    real totalMass =
                        (!constraint.objA->isStatic() ? constraint.objA->getMass() : 0.f) +
                        (!constraint.objB->isStatic() ? constraint.objB->getMass() : 0.f);
                    maxImpulse = Math::Max(maxImpulse, Math::Abs(deltaLambda) / totalMass);

                    if (!constraint.objA->isStatic()) {
                        real* solverImpulse = constraint.objA->getSolverImpulse();
                        for (u32 k = 0; k < 6; k++)
                            solverImpulse[k] += deltaLambda * row.derivedMass[k];
                    }
                    if (!constraint.objB->isStatic()) {
                        real* solverImpulse = constraint.objB->getSolverImpulse();
                        for (u32 k = 6; k < 12; k++)
                            solverImpulse[k - 6] += deltaLambda * row.derivedMass[k];
                    }
                }
            }

            if (maxImpulse <= maxImpulseThresshold) {
                break;
            }
        }

        // Apply Constraints
        for (u32 i = 0; i < numConstraints; i++) {
            auto& constraint = (*constraints[i]);
            auto numRows = constraint.numRows;

            constraint.lastImpulse = Vector3(0.f, 0.f, 0.f);

            for (u32 j = 0; j < numRows; j++) {
                auto& row = constraint.rows[j];
                row.multiplierCache = row.multiplier;

                if (!constraint.objA->isStatic()) {
                    real invmass = constraint.objA->getInverseMass();
                    Vector3 v(row.jacobian[0], row.jacobian[1], row.jacobian[2]);
                    v = v * invmass * timeDelta * row.multiplier * impulseRelaxation;
                    constraint.objA->setLinearVelocity(v + constraint.objA->getLinearVelocity());
                    constraint.lastImpulse += v;

                    const Matrix33* invInertiaTensor = constraint.objA->getInverseInertiaTensor();
                    Vector3 v2(row.jacobian[3], row.jacobian[4], row.jacobian[5]);
                    v2 = (*invInertiaTensor) * v2 * timeDelta * row.multiplier * impulseRelaxation * 2.f;
                    constraint.objA->setAngularVelocity(v2 + constraint.objA->getAngularVelocity());
                    constraint.lastImpulse += v2;
                }

                if (!constraint.objB->isStatic()) {
                    real invmass = constraint.objB->getInverseMass();
                    Vector3 v(row.jacobian[6], row.jacobian[7], row.jacobian[8]);
                    v = v * invmass * timeDelta * row.multiplier * impulseRelaxation;
                    constraint.objB->setLinearVelocity(v + constraint.objB->getLinearVelocity());
                    constraint.lastImpulse += v;

                    const Matrix33* invInertiaTensor = constraint.objB->getInverseInertiaTensor();
                    Vector3 v2(row.jacobian[9], row.jacobian[10], row.jacobian[11]);
                    v2 = (*invInertiaTensor) * v2 * timeDelta * row.multiplier * impulseRelaxation * 2.f;
                    constraint.objB->setAngularVelocity(v2 + constraint.objB->getAngularVelocity());
                    constraint.lastImpulse += v2;
                }
            }

            if (constraint.breakingThreshold > 0.f) {
                if (constraint.lastImpulse.lengthSquared() >=
                    constraint.breakingThreshold * constraint.breakingThreshold) {
                    constraint.active = false;
                }
            }
        }
    }

private:
    u32 numObjects;
    PhysicalObject* objects;
    Model* model;
    real sorWeight = 0.85f; // Weight used in projected Gauss-Seidel overrelaxation.
    real relaxation = 1.f;
    real impulseRelaxation = 0.1f;
    const real maxImpulsePenetrationThresshold = 0.0001f;
    const real maxImpulseThresshold = 0.1f;
    const real warmstartingFactor = 0.95f;
    real timeDelta;
    const u32 maxIterations = 10;
    const u32 penetrationsMaxIterations = 10;
};

} // namespace Kepler3D
