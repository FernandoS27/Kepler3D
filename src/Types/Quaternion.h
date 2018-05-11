#pragma once

#include "Types/Definitions.h"
#include "Types/Real.h"
#include "Types/Vector4.h"

class Quaternion;

class Quaternion : public Vector4 {

public:
    Quaternion();
    Quaternion(real cons[4]);
    Quaternion(Vector3 v2, real w);
    Quaternion(Vector4 v2);
    ~Quaternion() = default;
    KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion operator*(const Quaternion& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion operator*(real s) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion& operator*=(const Quaternion& v2);
    KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion conjugate() const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion reciprocal() const;
};
