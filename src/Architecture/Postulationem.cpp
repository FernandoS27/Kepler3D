
#include "Architecture/Postulationem.h"

void Postulationem::reset() {
    requirementVotes.clear();
}

void Postulationem::initActivity(Requirement req) {
    u32 id = static_cast<u32>(req);
    requirementVotes[id] = atomic<u32>(0);
    requirementVotes[id].store(0, std::memory_order_release);
}

void Postulationem::registerActivity(Requirement req) {
    u32 id = static_cast<u32>(req);
    requirementVotes[id].fetch_add(1, std::memory_order_release);
}

void Postulationem::registerActivities(Requirement req, u32 amount) {
    u32 id = static_cast<u32>(req);
    requirementVotes[id].fetch_add(amount, std::memory_order_release);
}

void Postulationem::deregisterActivity(Requirement req) {
    u32 id = static_cast<u32>(req);
    requirementVotes[id].fetch_sub(1, std::memory_order_release);
}

bool Postulationem::fullfilled(Requirement req) const {
    u32 id = static_cast<u32>(req);
    return (requirementVotes[id].load(std::memory_order_acquire) == 0);
}
