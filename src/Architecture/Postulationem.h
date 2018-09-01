#pragma once

#include <atomic>
#include <unordered_set>
#include <vector>

#include "Architecture/Requirement.h"
#include "Types/Types.h"

namespace Kepler3D {

class Postulationem {

public:
    explicit Postulationem() : requirementVotes(64), activities(64) {}

    void reset();

    void registerActivity(Requirement req);
    void registerActivities(Requirement req, u32 amount);
    void deregisterActivity(Requirement req);

    bool hasActivity(Requirement req);

    bool fullfilled(Requirement req) const;

    // Unused
    Postulationem(Postulationem const&) = delete;
    void operator=(Postulationem const&) = delete;

private:
    std::vector<std::atomic<u32>> requirementVotes;
    std::unordered_set<u32> activities;

    void initActivity(Requirement req);
};

} // namespace Kepler3D
