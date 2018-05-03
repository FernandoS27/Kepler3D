#pragma once

#include "Architecture/Model.h"
#include "Architecture/Scheduler.h"

class Engine {
public:
    Engine() : scheduler(), primal(), secondary() {
        present = &primal;
        past = &secondary;
    }

    Scheduler* getScheduler() {
        return &scheduler;
    }

    Model* getPresent() {
        return present;
    }

    Model* getPast() {
        return past;
    }

    void start() {
      lock = true;
    }

    void end() {
      Model* tmp = present;
      present = past;
      past = tmp;
      Postulationem& p = Postulationem::getInstance();
      p.reset();
    }

private:
    bool lock;
    Scheduler scheduler;
    Model primal;
    Model secondary;
    Model* present;
    Model* past;
}
