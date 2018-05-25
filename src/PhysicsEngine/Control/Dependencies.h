#pragma once

#include "Architecture/Architecture.h"

namespace Kepler3D {

class Dependency : public Requirement {
public:
    static const Dependency ApplyForces;
    static const Dependency CollissionsChecked;
    static const Dependency CollissionsSolved;
}

const Dependency Dependency::ApplyForces;
const Dependency Dependency::CollissionsChecked;
const Dependency Dependency::CollissionsSolved;

} // Kepler3D
