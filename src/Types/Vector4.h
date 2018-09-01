#pragma once

#include <iostream>
#include "Types/Real.h"
#include "Types/Vector3.h"

namespace Kepler3D {

class Matrix44;

class Vector4 {

    friend class Vector3;
    friend class Matrix44;

protected:
    alignas(vector_align) real base[4];

public:
    Vector4();
    Vector4(real x, real y, real z, real w);
    Vector4(const real cons[4]);
    Vector4(Vector3 v2, real w);
    Vector4(const Vector3& v2);
    Vector4(const Vector4& v2);
    Vector4(Vector4&& x) = default;
    ~Vector4() = default;
    KEPLER_INLINE real x() const {
        return base[0];
    }
    KEPLER_INLINE real y() const {
        return base[1];
    }
    KEPLER_INLINE real z() const {
        return base[2];
    }
    KEPLER_INLINE real w() const {
        return base[3];
    }
    KEPLER_INLINE void setIndex(u32 index, real value) {
        base[index] = value;
    }
    KEPLER_INLINE real& operator[](u32 index) {
        return base[index];
    }
    KEPLER_VECCALL Vector4 operator+(const Vector4& v2) const;
    KEPLER_VECCALL Vector4& operator+=(const Vector4& v2);
    KEPLER_VECCALL Vector4 operator-(const Vector4& v2) const;
    KEPLER_VECCALL Vector4 operator-() const;
    KEPLER_VECCALL Vector4& operator-=(const Vector4& v2);
    KEPLER_VECCALL Vector4 operator*(const Vector4& v2) const;
    KEPLER_VECCALL Vector4& operator*=(const Vector4& v2);
    KEPLER_VECCALL Vector4 operator*(real s) const;
    KEPLER_VECCALL Vector4 operator*(int s) const;
    KEPLER_VECCALL Vector4& operator*=(real s);
    KEPLER_VECCALL Vector4& operator*=(int s);
    KEPLER_VECCALL Vector4 operator/(real s) const;
    KEPLER_VECCALL bool operator==(const Vector4& v2) const;
    KEPLER_VECCALL bool operator!=(const Vector4& v2) const;
    Vector4& operator=(const Vector4& a);
    Vector4& operator=(Vector4&& a) = default;
    KEPLER_VECCALL bool similar(const Vector4& v2);
    KEPLER_VECCALL real dot(const Vector4& v2) const;
    // KEPLER_VECCALL Vector4 cross(const Vector4& v2); //mostly unneeded
    real lengthSquared() const;
    real length() const;
    KEPLER_VECCALL Vector4 normal() const;
    KEPLER_VECCALL void normalize();
    KEPLER_VECCALL void project(const Vector4& v2);
    KEPLER_VECCALL Vector4 projection(const Vector4& v2) const;
    KEPLER_VECCALL Vector4 reflect(const Vector4& planeCenter, const Vector4& planeNormal);
    friend std::ostream& operator<<(std::ostream& os, const Vector4& v);
};

} // namespace Kepler3D
