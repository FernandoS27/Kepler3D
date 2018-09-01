#pragma once

#include <atomic>
#include "Architecture/Architecture.h"
#include "PhysicsEngine/Model.h"

namespace Kepler3D {

class PhysicsEngine : public Engine {
public:
    PhysicsEngine(u32 cores = 0) : Engine(cores), model() {}
    ~PhysicsEngine() = default;

    Model* getModel();

    void step(real deltaTime);

    static const u32 LOW_PRIORITY;
    static const u32 MEDIUM_PRIORITY;
    static const u32 HIGH_PRIORITY;

    void start();
    void end();

private:
    std::atomic<bool> started;
    std::atomic<bool> lock;
    Model model;
};

} // namespace Kepler3D
