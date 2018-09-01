#pragma once

#include "Architecture/Architecture.h"

namespace Kepler3D {

class Dependency : public Requirement {
public:

    static const Dependency ApplyForces;
    static const Dependency Broadphase;
    static const Dependency Narrowphase;
    static const Dependency ResolvedManifolds;
    static const Dependency PrepareConstraints;
    static const Dependency ResolveConstraints;
    static const Dependency Integrate;

};

const Dependency Dependency::ApplyForces;
const Dependency Dependency::Broadphase;
const Dependency Dependency::Narrowphase;
const Dependency Dependency::ResolvedManifolds;
const Dependency Dependency::PrepareConstraints;
const Dependency Dependency::ResolveConstraints;
const Dependency Dependency::Integrate;

} // Kepler3D
