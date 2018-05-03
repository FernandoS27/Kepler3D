#pragma once

#include <atomic>
#include <vector>

#include "Architecture/Requirement.h"

class Postulationem {

public:
    static Postulationem& getInstance() {
        static Postulationem instance;
        return instance;
    }

    void reset();
    void initActivity(Requirement req);
    void registerActivity(Requirement req);
    void registerActivities(Requirement req, u32 amount);
    void deregisterActivity(Requirement req);

    bool fullfilled(Requirement req) const;

    // Unused
    Postulationem(Postulationem const&) = delete;
    void operator=(Postulationem const&) = delete;

private:
    Postulationem() {}

    std::vector<std::atomic<u32>> requirementVotes;
}
