#pragma once

#include "Definitions.h"
#include "real.h"

constexpr uint32_t vector4_align = sizeof(real) * 4 * KEPLER_PRECISSION;

class Quaternion;

class Vector4 {
protected:
    alignas(vector4_align) real base[4];

public:
    Vector4(real cons[4]);
    Vector4(Vector3 v2, real w);
    Vector4(Vector4 v2);
    Vector4(Quaternion v2);
    ~Vector4() = default;
    KEPLER_INLINE real x() const;
    KEPLER_INLINE real y() const;
    KEPLER_INLINE real z() const;
    KEPLER_INLINE real w() const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 operator+(const Vector4& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& operator+=(const Vector4& v2);
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 operator-(const Vector4& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& operator-=(const Vector4& v2);
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 operator*(const Vector4& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& operator*=(const Vector4& v2);
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 operator*(real s) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 operator*(int s) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& operator*=(real s);
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& operator*=(int s);
    KEPLER_VECCALL KEPLER_HINT_INLINE bool operator==(const Vector4& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE bool operator!=(const Vector4& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE real dot(const Vector4& v2);
    // KEPLER_VECCALL Vector4 cross(const Vector4& v2); //mostly unneeded
    KEPLER_INLINE real lengthSquared();
    KEPLER_HINT_INLINE real length();
    KEPLER_VECCALL Vector4 normal() const;
    KEPLER_VECCALL void normalize();
    KEPLER_VECCALL void project(const Vector4& v2);
    KEPLER_VECCALL Vector4 projection(const Vector4& v2) const;
    KEPLER_VECCALL Vector4 reflect(const Vector4& planeCenter, const Vector4& planeNormal);
};
