#pragma once

#include "Definitions.h"
#include "real.h"

constexpr uint32_t vector4_align = sizeof(real) * 4 * KEPLER_PRECISSION;

class Quaternion;

class Quaternion : public Vector4 {

public:
    Quaternion();
    Quaternion(real[4] cons);
    Quaternion(Vector3 v2, real w);
    Quaternion(Vector3 v2, float w);
    Quaternion(Vector4 v2);
    ~Quaternion() = default;
    KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion operator*(const Quaternion& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion& operator*=(const Quaternion& v2);
    KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion conjugate() const;
};
