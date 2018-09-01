#pragma once

#include <iostream>
#include "Types/Real.h"

namespace Kepler3D {

class Matrix44;
class Vector4;

class Vector3 {
    friend class Matrix44;
    friend class Vector4;

private:
    // 4th is always zero, just kept for SIMD compiler optimizations.
    alignas(vector_align) real base[4];

public:
    Vector3();
    Vector3(real x, real y, real z);
    Vector3(real newBase[4]);
    Vector3(const Vector3& v);
    Vector3(const Vector4& v);
    Vector3(Vector3&& x) = default;
    ~Vector3() = default;
    KEPLER_INLINE real x() const {
        return base[0];
    }
    KEPLER_INLINE real y() const {
        return base[1];
    }
    KEPLER_INLINE real z() const {
        return base[2];
    }
    KEPLER_INLINE void setIndex(u32 index, real value) {
        base[index] = value;
    }
    KEPLER_INLINE real& operator[](u32 index) {
        return base[index];
    }
    KEPLER_VECCALL Vector3 operator+(const Vector3& v2) const;
    KEPLER_VECCALL Vector3& operator+=(const Vector3& v2);
    KEPLER_VECCALL Vector3 operator-(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 operator-() const;
    KEPLER_VECCALL Vector3& operator-=(const Vector3& v2);
    KEPLER_VECCALL Vector3 operator*(const Vector3& v2) const;
    KEPLER_VECCALL Vector3& operator*=(const Vector3& v2);
    KEPLER_VECCALL Vector3 operator*(real s) const;
    friend KEPLER_VECCALL Vector3 operator*(real s, const Vector3 v);
    KEPLER_VECCALL Vector3 operator*(int s) const;
    KEPLER_VECCALL Vector3& operator*=(real s);
    KEPLER_VECCALL Vector3& operator*=(int s);
    KEPLER_VECCALL bool operator==(const Vector3& v2) const;
    KEPLER_VECCALL bool operator!=(const Vector3& v2) const;
    KEPLER_VECCALL bool similar(const Vector3& v2);
    KEPLER_VECCALL real dot(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 cross(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 min(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 max(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 abs() const;
    KEPLER_VECCALL Vector3& operator=(const Vector3& other);
    KEPLER_VECCALL void swap(Vector3& v2);
    Vector3& operator=(Vector3&& a) = default;
    real lengthSquared() const;
    real length() const;
    real angleBetween(const Vector3& v2);
    KEPLER_VECCALL void findOrthogonal(Vector3& v1, Vector3& v2);
    KEPLER_VECCALL Vector3 normal() const;
    KEPLER_VECCALL void normalize();
    KEPLER_VECCALL void project(const Vector3& v2);
    KEPLER_VECCALL Vector3 projection(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 reflect(const Vector3& planeCenter, const Vector3& planeNormal);
    friend std::ostream& operator<<(std::ostream& os, const Vector3& v);
};

} // namespace Kepler3D
