#pragma once

#include "Types/Types.h"

namespace Kepler3D {

struct Transform {
    Vector3 position;
    Quaternion rotation;
    Vector3 scale;
};

} // namespace Kepler3D
