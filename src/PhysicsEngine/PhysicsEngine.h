#pragma once

#include "Architecture/Architecture.h"

class PhysicsEngine : public Engine {
public:
    PhysicsEngine() : Engine(), primal(), secondary() {
        present = &primal;
        past = &secondary;
    }

    Model* getPresent() {
        return present;
    }

    Model* getPast() {
        return past;
    }

    void start() {
        Engine::start();
        lock = true;
    }

    void end() {
        Engine::end();
        Model* tmp = present;
        present = past;
        past = tmp;
        lock = false;
    }

private:
    bool lock;
    Model primal;
    Model secondary;
    Model* present;
    Model* past;
};
