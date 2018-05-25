#pragma once

#include "Architecture/Architecture.h"
#include "PhysicsEngine/Model.h"
#include "PhysicsEngine/Actions/ForceValidator.h"
#include "PhysicsEngine/Actions/Integrator.h"

namespace Kepler3D {

const u32 LOW_PRIORITY = 20;
const u32 MEDIUM_PRIORITY = 40;
const u32 HIGH_PRIORITY = 60;

class PhysicsEngine : public Engine {
public:
    PhysicsEngine() : Engine(), primal(), secondary() {
        present = &primal;
        past = &secondary;
        lastTime = std::chrono::system_clock::now();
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
        scheduler->init();
    }

    void run() {
        PhysicalObject* objs;
        present->accessPhysicalObjects(&objs);
        Force* forces;
        present->accessGlobalForces(&forces);
        u32 numObjs = present->getPhysicalObjectsSize();
        u32 numForces = present->getGlobalForcesSize();

        auto tmp = lastTime;
        lastTime = std::chrono::system_clock::now();
        std::chrono::duration<double> elapsedTime = lastTime - tmp;
        float timeRatio = elapsedTime.count();

        const u32 workSize = 32;
        u32 i = numObjs;
        for (; i >= workSize; i -= workSize) {
          scheduler->queue(make_unique<CommandForceApplyer>(this, LOW_PRIORITY, forces, numForces, objs, i - workSize, i));
          scheduler->queue(make_unique<CommandIntegrator>(this, MEDIUM_PRIORITY, objs, i - workSize, i, timeRatio));
        }
        scheduler->queue(make_unique<CommandForceApplyer>(this, LOW_PRIORITY, forces, numForces, objs, 0, i));
        scheduler->queue(make_unique<CommandIntegrator>(this, MEDIUM_PRIORITY, objs, 0, i, timeRatio));
        scheduler->run();
    }

    void end() {
        Engine::end();
        lock = false;
    }

private:
    bool lock;
    Model primal;
    Model secondary;
    Model* present;
    Model* past;

    std::chrono::time_point<std::chrono::system_clock> lastTime;
};

} // Kepler3D
