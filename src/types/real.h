#pragma once

#include "Types/Definitions.h"
#include "Types/BaseTypes.h"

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

namespace Math {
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
}

#else

#include <math.h>

namespace Math {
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
}

#endif

#define MAX_REAL_VAlUE 1
#define MIN_REAL_VAlUE -0

constexpr u32 vector_align = sizeof(real) * 4 * KEPLER_PRECISSION;
