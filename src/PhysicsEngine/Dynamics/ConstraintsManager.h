#pragma once

#include <unordered_map>
#include <utility>
#include "Common/MemoryPool.h"
#include "Common/unordered_vector.h"
#include "PhysicsEngine/Dynamics/Constraint.h"
#include "PhysicsEngine/Dynamics/ContactConstraint.h"
#include "PhysicsEngine/Dynamics/FrictionConstraint.h"
#include "Types/Types.h"

namespace Kepler3D {

class ConstraintsManager {

public:
    ConstraintsManager() : allConstraints(), contactConstraints(), constraintRowsPool() {
        constraintsCount = 0;
    };
    ~ConstraintsManager() = default;

    inline u32 insertContactConstraint(PhysicalObject* objA, PhysicalObject* objB,
                                        const Vector3& position, const Vector3& normal,
                                        real penetration) {
        u32 index = contactConstraints.emplace( objA, objB, position, normal, penetration);
        constraintsCount++;
        return index;
    }

    inline u32 insertFrictionConstraint(PhysicalObject* objA, PhysicalObject* objB,
                                        const Vector3& position, const Vector3& normal) {
        u32 index = frictionConstraints.emplace( objA, objB, position, normal);
        constraintsCount++;
        return index;
    }

    MemoryPool<ContactConstraint, 256>& accessContactConstraints() {
        return contactConstraints;
    }

    MemoryPool<FrictionConstraint, 256>& accessFrictionConstraints() {
        return frictionConstraints;
    }

    void rebuildIndexer() {
        allConstraints.clear();
        for(u32 i = 0; i < frictionConstraints.size(); i++) {
            allConstraints.push_back(&frictionConstraints[i]);
        }
        for(u32 i = 0; i < contactConstraints.size(); i++) {
            allConstraints.push_back(&contactConstraints[i]);
        }
    }

    inline void resetConstraints() {
        contactConstraints.clear();
        frictionConstraints.clear();
        // clear friction constraints
        allConstraints.clear();
        constraintsCount = 0;
    }

    inline Constraint** getAllConstraints() {
        return allConstraints.data();
    }

    inline u32 getNumConstraints() {
        return constraintsCount;
    }

    Constraint::Row* newRows(u32 amount) {
        if (rowsBlobPool.count(amount) > 0) {
            if (rowsBlobPool[amount].size() > 0) {
                u32 i = static_cast<u32>(rowsBlobPool[amount].size() - 1);
                Constraint::Row* result = &constraintRowsPool[rowsBlobPool[amount][i].index];
                rowsBlobPool[amount].pop_back();
                return result;
            }
        }
        u32 s = static_cast<u32>(constraintRowsPool.size());
        if (s + amount > constraintRowsPool.capacity())
            constraintRowsPool.reserve(s * 2);
        Constraint::Row r;
        constraintRowsPool.resize(s + amount, r);
        return &constraintRowsPool[s];
    }

    void deleteRow(Constraint::Row* row, u32 amount) {
        u64 distance = reinterpret_cast<u64>(row) - reinterpret_cast<u64>(constraintRowsPool.data());
        u32 index = static_cast<u32>(distance / sizeof(Constraint::Row));
        if (rowsBlobPool.count(amount) == 0)
            rowsBlobPool.emplace(std::make_pair(amount, std::unordered_vector<FreeRowBlob, 64>()));
        rowsBlobPool[amount].emplace_back(index, amount);
    }

private:
    struct FreeRowBlob {
        u32 index;
        u32 amount;
        FreeRowBlob(u32 i, u32 a) : index(i), amount(a) {}
    };

    std::unordered_vector<Constraint*, 64> allConstraints;
    MemoryPool<ContactConstraint, 256> contactConstraints;
    MemoryPool<FrictionConstraint, 256> frictionConstraints;
    std::unordered_vector<Constraint::Row, 64> constraintRowsPool;
    std::unordered_map<u32, std::unordered_vector<FreeRowBlob, 64>> rowsBlobPool;
    u32 constraintsCount;
};

} // namespace Kepler3D
