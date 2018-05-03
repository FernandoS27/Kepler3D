#pragma once

#include "Architecture/Requirement.h"

class Engine;

class Command {
public:
    Command(Engine* owner, uint32_t priority, std::list<Requirement> needed = { Requirement::None }) {
        this->owner = owner;
        this->priority = priority;
        this->needed = needed;
    }
    ~Command() = default;

    virtual void execute() = 0;

    bool ready() {
        Postulationem& p = Postulationem::getInstance();
        bool result = true;
        for (n : needed)
          result = result & p.fullfilled(needed);
        return result;
    }
    u32 priority;

protected:
    Engine* owner;
    std::list<Requirement> needed;
};
