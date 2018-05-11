#pragma once

#include "Types/Definitions.h"
#include "Types/Real.h"
#include "Types/Vector3.h"

class Quaternion;

class Vector4 {
protected:
    alignas(vector_align) real base[4];

public:
    Vector4();
    Vector4(real cons[4]);
    Vector4(Vector3 v2, real w);
    Vector4(const Vector4& v2);
    ~Vector4() = default;
    real x() const;
    real y() const;
    real z() const;
    real w() const;
    KEPLER_VECCALL Vector4 operator+(const Vector4& v2) const;
    KEPLER_VECCALL Vector4& operator+=(const Vector4& v2);
    KEPLER_VECCALL Vector4 operator-(const Vector4& v2) const;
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
    KEPLER_VECCALL real dot(const Vector4& v2) const;
    // KEPLER_VECCALL Vector4 cross(const Vector4& v2); //mostly unneeded
    real lengthSquared() const;
    real length() const;
    KEPLER_VECCALL Vector4 normal() const;
    KEPLER_VECCALL void normalize();
    KEPLER_VECCALL void project(const Vector4& v2);
    KEPLER_VECCALL Vector4 projection(const Vector4& v2) const;
    KEPLER_VECCALL Vector4 reflect(const Vector4& planeCenter, const Vector4& planeNormal);
};
