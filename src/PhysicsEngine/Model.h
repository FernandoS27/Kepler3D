#pragma once

#include <unordered_map>
#include <utility>
#include "Common/MemoryPool.h"
#include "Common/ThreadUtils.h"
#include "Common/unordered_vector.h"
#include "PhysicsEngine/Dynamics/ConstraintsManager.h"
#include "PhysicsEngine/Physics/Force.h"
#include "PhysicsEngine/Physics/Manifold.h"
#include "PhysicsEngine/Physics/Material.h"
#include "PhysicsEngine/Physics/PhysicalObject.h"
#include "PhysicsEngine/Shapes/ShapesManager.h"
#include "PhysicsEngine/Structures/BHTree.h"
#include "Types/Types.h"

namespace Kepler3D {

class Model {

public:
    Model()
        : broadphaseChecks(), broadphaseTree(), manifolds(), objects(), globalForces(), materials(),
          shapesManager(), constraintsManager() {
        objects.reserve(1024);
    };
    ~Model() = default;

    u32 insertPhysicalObject(u32 shapeId, u32 materialId, Transform& transform, bool isStatic) {
        u32 index = objectsIndex;
        objectsMap[objectsIndex] = static_cast<s32>(objects.size());
        objectsIndex++;
        auto* m = getMaterial(materialId);
        auto* s = shapesManager.getShape(shapeId);
        u32 flags = isStatic ? 0 : static_cast<u32>(PhysicalState::STATE_DYNAMIC);
        objects.emplace_back(m, s, transform.position, transform.rotation, flags);
        return index;
    }

    void deletePhysicalObject(u32 id) {
        objectsMap[id] = -1;
        objectsMap[static_cast<s32>(objects.size() - 1)] = id;
        objects.erase(static_cast<int>(id));
    }

    PhysicalObject* getPhysicalObject(u32 id) {
        return &objects[objectsMap[id]];
    }

    u32 insertGlobalForce(Force* f) {
        u32 index = forcesIndex;
        forcesMap[forcesIndex] = static_cast<s32>(globalForces.size());
        forcesIndex++;
        globalForces.push_back(f);
        return index;
    }

    void deleteGlobalForce(u32 id) {
        forcesMap[id] = -1;
        forcesMap[static_cast<s32>(globalForces.size() - 1)] = id;
        globalForces.erase(static_cast<int>(id));
    }

    Force* getGlobalForce(u32 id) {
        return globalForces[forcesMap[id]];
    }

    u32 insertMaterial(const Material& m) {
        u32 index = materials.insert(m);
        return index;
    }

    void deleteMaterial(u32 id) {
        materials.erase(id);
    }

    Material* getMaterial(u32 id) {
        return &materials[id];
    }

    void accessPhysicalObjects(PhysicalObject** p) {
        (*p) = objects.data();
    }

    void accessGlobalForces(Force*** p) {
        (*p) = globalForces.data();
    }

    MemoryPool<Material, 64>& accessMaterials() {
        return materials;
    }

    u32 getGlobalForcesSize() {
        return static_cast<u32>(globalForces.size());
    }

    u32 getPhysicalObjectsSize() {
        return static_cast<u32>(objects.size());
    }

    u32 getMaterialsSize() {
        return static_cast<u32>(materials.size());
    }

    ConstraintsManager& accesConstraintsManager() {
        return constraintsManager;
    }

    ShapesManager& accesShapesManager() {
        return shapesManager;
    }

    // Members
public:
    std::unordered_vector<std::pair<u32, u32>, 64> broadphaseChecks;
    std::unordered_map<u32, s32> broadphaseProxyMap;
    SpinLock broadphaseLock;
    BHTree<u32> broadphaseTree;

    std::unordered_vector<Manifold, 64> manifolds;
    SpinLock narrowphaseLock;

private:
    u32 objectsIndex = 0;
    u32 forcesIndex = 0;
    u32 materialsIndex = 0;
    std::unordered_vector<PhysicalObject, 64> objects;
    std::unordered_vector<Force*, 64> globalForces;
    MemoryPool<Material, 64> materials;
    ShapesManager shapesManager;
    ConstraintsManager constraintsManager;
    std::unordered_map<s32, s32> objectsMap;
    std::unordered_map<s32, s32> forcesMap;
    std::unordered_map<s32, s32> materialsMap;
};

} // namespace Kepler3D
