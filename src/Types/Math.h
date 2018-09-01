

#include <algorithm>
#include <limits>
#include <math.h>
#include "Types/BaseTypes.h"
#include "Types/Definitions.h"

namespace Kepler3D {

namespace Math {

KEPLER_INLINE s32 Abs(s32 value) {
    return value >= 0 ? value : -value;
}
KEPLER_INLINE s32 Min(s32 value1, s32 value2) {
    return std::min(value1, value2);
}
KEPLER_INLINE s32 Max(s32 value1, s32 value2) {
    return std::max(value1, value2);
}

} // namespace Math

} // namespace Kepler3D
