#include "Architecture/Command.h"
#include "Architecture/Engine.h"

namespace Kepler3D {

Command::Command(Engine* owner, uint32_t priority, std::list<Requirement> reqs,
                 std::list<Requirement> subscriptions) {
    this->owner = owner;
    this->priority = priority;
    for (auto r : reqs)
        if (r)
            this->needed.push_back(r);
    for (auto s : subscriptions)
        if (s) {
            Postulationem* p = owner->voteSystem();
            p->registerActivity(s);
            this->subscriptions.push_back(s);
        }
}
Command::~Command() {
    for (auto s : subscriptions) {
        Postulationem* p = owner->voteSystem();
        p->deregisterActivity(s);
    }
}

bool Command::ready() {
    Postulationem* p = owner->voteSystem();
    bool result = true;
    for (auto n : needed)
        result = result & p->fullfilled(n) & (!(n) | p->hasActivity(n));
    return result;
}

bool Command::operator>(Command const& rhs) {
    return priority > rhs.priority;
}

bool Command::operator<(Command const& rhs) {
    return priority < rhs.priority;
}

} // namespace Kepler3D
