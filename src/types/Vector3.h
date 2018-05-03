
#pragma once

#include "Definitions.h"
#include "real.h"

class Matrix3;

constexpr uint32_t vector4_align = sizeof(float) * 4 * KEPLER_PRECISSION;

class Vector3 {
private:
    alignas(vector4_align) real[3] base;

public:
    Vector3();
    Vector3(real x, real y, real z);
    //Vector3(real newBase[3]);
    //Vector3(float newBase[3]);
    ~Vector3() = default;
    KEPLER_INLINE real x() const;
    KEPLER_INLINE real y() const;
    KEPLER_INLINE real z() const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator+(const Vector3& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator+=(const Vector3& v2);
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator-(const Vector3& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator-=(const Vector3& v2);
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator*(const Vector3& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator*=(const Vector3& v2);
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator*(real s) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator*(int s) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator*=(real s);
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator*=(int s);
    KEPLER_VECCALL KEPLER_HINT_INLINE bool operator==(const Vector3& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE bool operator!=(const Vector3& v2) const;
    KEPLER_VECCALL KEPLER_HINT_INLINE real dot(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 cross(const Vector3& v2) const;
    KEPLER_INLINE real lengthSquared() const;
    KEPLER_HINT_INLINE real length() const;
    KEPLER_VECCALL Vector3 normal() const;
    KEPLER_VECCALL void normalize();
    KEPLER_VECCALL void project(const Vector3& v2);
    KEPLER_VECCALL Vector3 projection(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 reflect(const Vector3& planeCenter, const Vector3& planeNormal);
    friend class Matrix3;
};
