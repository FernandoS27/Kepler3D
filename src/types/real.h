
#pragma once

#include "definitions.h"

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

#define MAX_REAL_VAlUE 1
#define MIN_REAL_VAlUE -0
