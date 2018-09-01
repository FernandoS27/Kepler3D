
#include "Architecture/Postulationem.h"

namespace Kepler3D {

void Postulationem::reset() {
    requirementVotes.clear();
    activities.clear();
}

void Postulationem::initActivity(Requirement req) {
    u32 id = static_cast<u32>(req);
    activities.insert(id);
    requirementVotes[id] = 0;
}

bool Postulationem::hasActivity(Requirement req) {
    u32 id = static_cast<u32>(req);
    return activities.count(id) > 0;
}

void Postulationem::registerActivity(Requirement req) {
    u32 id = static_cast<u32>(req);
    if (!hasActivity(req))
        initActivity(req);
    requirementVotes[id].fetch_add(1, std::memory_order_release);
}

void Postulationem::registerActivities(Requirement req, u32 amount) {
    u32 id = static_cast<u32>(req);
    if (!hasActivity(req))
        initActivity(req);
    requirementVotes[id].fetch_add(amount, std::memory_order_release);
}

void Postulationem::deregisterActivity(Requirement req) {
    u32 id = static_cast<u32>(req);
    if (!hasActivity(req))
        return;
    requirementVotes[id].fetch_sub(1, std::memory_order_release);
}

bool Postulationem::fullfilled(Requirement req) const {
    u32 id = static_cast<u32>(req);
    return !req | (requirementVotes[id].load(std::memory_order_acquire) == 0);
}

} // namespace Kepler3D
