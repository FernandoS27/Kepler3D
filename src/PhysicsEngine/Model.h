#pragma once

#include "Types/Types.h"
#include <utility>

namespace Kepler3D {

class Model {

public:
    Model() : objects(), globalForces() {};
    Model(std::size_type reserve) : objects(reserve), globalForces() {};
    ~Model() = default;

    u32 insertPhysicalObject(PhysicalObject p) {
      objects.push_back(p);
    }

    void deletePhysicalObject(u32 id) {
      objects.erase(static_cast<int>(id));
    }

    u32 insertGlobalForce(Force f) {
      globalForces.push_back(f);
    }

    void deleteGlobalForce(u32 id) {
      globalForces.erase(static_cast<int>(id));
    }

    void accessPhysicalObjects(PhysicalObject** p) {
      (*p) = objects.data();
    }

    void accessGlobalForces(Force** p) {
      (*p) = globalForces.data();
    }

    u32 getGlobalForcesSize() {
      return globalForces.size();
    }

    u32 getPhysicalObjectsSize() {
      return objects.size();
    }

// Members
public:
    std::vector<std::vector<std::pair<u32, u32>, AlignmentAllocator<std::pair<u32, u32>, 64> >> collisionCheck;

private:
    std::unordered_vector<PhysicalObject, 64> objects;
    std::unordered_vector<Force, 64> globalForces;

};

} // Kepler3D
