#pragma once

#include "Architecture/Architecture.h"
#include "PhysicsEngine/PhysicsEngine.h"
#include "PhysicsEngine/Control/Dependencies.h"

namespace Kepler3D {

class PhysicsCommand : public Command {
public:
    PhysicsCommand(PhysicsEngine *owner, uint32_t priority, std::list<Requirement> reqs = {Requirement::None},
            std::list<Requirement> subscriptions = {Requirement::None}) : Command(owner, priority, reqs, subscriptions) {
              engine = owner;
            }
protected:
    PhysicsEngine* engine;
};

} // Kepler3D
