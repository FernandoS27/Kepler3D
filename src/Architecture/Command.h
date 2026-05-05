#pragma once

#include <list>
#include <memory>

#include "Architecture/Postulationem.h"
#include "Architecture/Requirement.h"
#include "Types/Types.h"

namespace Kepler3D {

class Engine;

class Command {
public:
    explicit Command(Engine* owner, uint32_t priority,
                     std::list<Requirement> reqs = {Requirement::None},
                     std::list<Requirement> subscriptions = {Requirement::None});
    virtual ~Command();

    virtual void execute() = 0;
    bool ready();
    bool operator>(Command const& rhs);
    bool operator<(Command const& rhs);

    struct Compare {
        bool operator()(std::unique_ptr<Command> const& c1, std::unique_ptr<Command> const& c2) {
            return c1->priority < c2->priority;
        }
    };

protected:
    u32 priority;
    Engine* owner;
    std::list<Requirement> needed;
    std::list<Requirement> subscriptions;
};

} // namespace Kepler3D
