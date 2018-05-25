#pragma once

#include "Types/BaseTypes.h"
#include "Types/Definitions.h"
#include "Types/FixedPoint.h"
#include <math.h>
#include <algorithm>

namespace Kepler3D {

#define KEPLER_PRECISSION 1
#if KEPLER_PRECISSION > 1
#ifdef USE_FIXED_POINT
typedef FixedPoint real;
#else
typedef f64 real;
#endif
#else
#ifdef USE_FIXED_POINT
typedef FixedPoint real;
#else
typedef f32 real;
#endif
#endif

#ifdef KEPLER_USE_FIXED_POINT
/*
namespace Math {
KEPLER_INLINE bool AreSimilar(real value1, real value2) {
  return false;
}
KEPLER_INLINE bool IsZero(real value) {
  return false;
}
KEPLER_INLINE real Abs(real value) {
    return 0;
}
KEPLER_INLINE real Min(real value1, real value2) {
    return 0;
}
KEPLER_INLINE real Max(real value1, real value2) {
    return 0;
}
KEPLER_INLINE real SquareRoot(real value) {
    return 0;
}
KEPLER_INLINE real Cos(real angle) {
    return 0;
}
KEPLER_INLINE real Sin(real angle) {
    return 0;
}
KEPLER_INLINE real Acos(real value) {
    return 0;
}
KEPLER_INLINE real Asin(real value) {
    return 0;
}
KEPLER_INLINE real Sign(real value) {
    return 0;
}
} // namespace Math
*/
#else

namespace Math {

const real Epsilon = 0.00001;

KEPLER_INLINE bool AreSimilar(real a, real b) {
    return fabs(a - b) <= ( (fabs(a) < fabs(b) ? fabs(b) : fabs(a)) * Epsilon);
}
KEPLER_INLINE bool IsZero(real value) {
  return std::abs(value) < Epsilon;
}
KEPLER_INLINE real Abs(real value) {
    return std::abs(value);
}
KEPLER_INLINE real Min(real value1, real value2) {
    return std::min(value1, value2);
}
KEPLER_INLINE real Max(real value1, real value2) {
    return std::max(value1, value2);
}
KEPLER_INLINE real SquareRoot(real value) {
    return std::sqrt(value);
}
KEPLER_INLINE real Cos(real angle) {
    return std::cos(angle);
}
KEPLER_INLINE real Sin(real angle) {
    return std::sin(angle);
}
KEPLER_INLINE real Acos(real value) {
    return std::acos(value);
}
KEPLER_INLINE real Asin(real value) {
    return std::asin(value);
}
KEPLER_INLINE real Sign(real value) {
    return value >= 0.f ? 1.f : -1.f;
}
} // namespace Math

#endif

#define MAX_REAL_VAlUE 1
#define MIN_REAL_VAlUE -0

constexpr u32 vector_align = sizeof(real) * 4 * KEPLER_PRECISSION;

} // Kepler3D
