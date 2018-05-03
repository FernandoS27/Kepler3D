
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
