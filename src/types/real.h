
#pragma once

#include "Definitions.h"

#define KEPLER_PRECISSION 1
#if KEPLER_PRECISSION > 1
#ifdef USE_FIXED_POINT
typedef FixedPoint real;
#else
typedef double real;
#endif
#else
#ifdef USE_FIXED_POINT
typedef FixedPoint real;
#else
typedef float real;
#endif
#endif

namespace Math {
  KEPLER_INLINE real SquareRoot(real value);
  KEPLER_INLINE real Cos(real angle);
  KEPLER_INLINE real Sin(real angle);
  KEPLER_INLINE real Acos(real value);
  KEPLER_INLINE real Asin(real value);
}

#define MAX_REAL_VAlUE 1
#define MIN_REAL_VAlUE -0
