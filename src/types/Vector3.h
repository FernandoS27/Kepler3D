#pragma once

#include "Types/Definitions.h"
#include "Types/Real.h"

class Matrix3;

class Vector3 {
private:
    alignas(vector_align) real base[3];

public:
    Vector3();
    Vector3(real x, real y, real z);
    // Vector3(real newBase[3]);
    ~Vector3() = default;
    real x() const;
    real y() const;
    real z() const;
    KEPLER_VECCALL Vector3 operator+(const Vector3& v2) const;
    KEPLER_VECCALL Vector3& operator+=(const Vector3& v2);
    KEPLER_VECCALL Vector3 operator-(const Vector3& v2) const;
    KEPLER_VECCALL Vector3& operator-=(const Vector3& v2);
    KEPLER_VECCALL Vector3 operator*(const Vector3& v2) const;
    KEPLER_VECCALL Vector3& operator*=(const Vector3& v2);
    KEPLER_VECCALL Vector3 operator*(real s) const;
    KEPLER_VECCALL Vector3 operator*(int s) const;
    KEPLER_VECCALL Vector3& operator*=(real s);
    KEPLER_VECCALL Vector3& operator*=(int s);
    KEPLER_VECCALL bool operator==(const Vector3& v2) const;
    KEPLER_VECCALL bool operator!=(const Vector3& v2) const;
    KEPLER_VECCALL real dot(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 cross(const Vector3& v2) const;
    real lengthSquared() const;
    real length() const;
    KEPLER_VECCALL Vector3 normal() const;
    KEPLER_VECCALL void normalize();
    KEPLER_VECCALL void project(const Vector3& v2);
    KEPLER_VECCALL Vector3 projection(const Vector3& v2) const;
    KEPLER_VECCALL Vector3 reflect(const Vector3& planeCenter, const Vector3& planeNormal);
    friend class Matrix3;
};
