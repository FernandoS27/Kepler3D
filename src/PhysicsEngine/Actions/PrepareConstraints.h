#pragma once

#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandPrepareConstraints : public PhysicsCommand {
public:
    CommandPrepareConstraints(PhysicsEngine* owner, uint32_t priority, Model* model, real timeDelta, u32 start, u32 end)
        : PhysicsCommand(owner, priority, {Dependency::Narrowphase},
                         {Dependency::PrepareConstraints}) {
        this->start = start;
        this->end = end;
        this->model = model;
        timePaced = timeDelta;
    }

    inline void prepareConstraints(Constraint& constraint, real timeDelta) {
        auto numRows = constraint.numRows;
        constraint.update(timeDelta);
        for (u32 j = 0; j < numRows; j++) {
            auto& row = constraint.rows[j];
            row.multiplier = 0.f;
            row.computeDerivedMass();   // JM^(-1)
            row.computeEffectiveMass(); // JM^(-1)J^T
            row.computeEta(timeDelta);  // current lambda
        }
    }

    void execute() {
        auto& constraintsManager = model->accesConstraintsManager();
        Constraint** constraints = constraintsManager.getAllConstraints();
        for (u32 i = start; i < end; i++)
            prepareConstraints((*constraints[i]), timePaced);
    }

private:
    uint32_t start, end;
    Model* model;
    float timePaced;
};

} // namespace Kepler3D
