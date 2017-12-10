
#pragma once

#include "definitions.h"
#include "real.h"

struct Vector3;

constexpr uint32_t vector4_align = sizeof(float) * 4 * KEPLER_PRECISSION;

class Vector3 {
private:
    alignas(vector4_align) real[3] base;

public:
    KEPLER_INLINE real x() const {
        return base[0];
    }
    KEPLER_INLINE real y() const {
        return base[1];
    }
    KEPLER_INLINE real z() const {
        return base[2];
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator+(const Vector3& v2) const {
        Vector3 v;
        v[0] = this->base[0] + v2.base[0];
        v[1] = this->base[1] + v2.base[1];
        v[2] = this->base[2] + v2.base[2];
        return v;
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator+=(const Vector3& v2) {
        this->base[0] = this->base[0] + v2.base[0];
        this->base[1] = this->base[1] + v2.base[1];
        this->base[2] = this->base[2] + v2.base[2];
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator-(const Vector3& v2) const {
        Vector3 v;
        v[0] = this->base[0] - v2.base[0];
        v[1] = this->base[1] - v2.base[1];
        v[2] = this->base[2] - v2.base[2];
        return v;
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator-=(const Vector3& v2) {
        this->base[0] = this->base[0] - v2.base[0];
        this->base[1] = this->base[1] - v2.base[1];
        this->base[2] = this->base[2] - v2.base[2];
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator*(const Vector3& v2) const {
        Vector3 v;
        v[0] = this->base[0] * v2.base[0];
        v[1] = this->base[1] * v2.base[1];
        v[2] = this->base[2] * v2.base[2];
        return v;
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator*=(const Vector3& v2) {
        this->base[0] = this->base[0] * v2.base[0];
        this->base[1] = this->base[1] * v2.base[1];
        this->base[2] = this->base[2] * v2.base[2];
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator*(real s) const {
        Vector3 v;
        v[0] = this->base[0] * s;
        v[1] = this->base[1] * s;
        v[2] = this->base[2] * s;
        return v;
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 operator*(int s) const {
        Vector3 v;
        v[0] = this->base[0] * (real)s;
        v[1] = this->base[1] * (real)s;
        v[2] = this->base[2] * (real)s;
        return v;
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator*=(real s) {
        this->base[0] = this->base[0] * s;
        this->base[1] = this->base[1] * s;
        this->base[2] = this->base[2] * s;
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& operator*=(int s) {
        this->base[0] = this->base[0] * (real)s;
        this->base[1] = this->base[1] * (real)s;
        this->base[2] = this->base[2] * (real)s;
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE bool operator==(const Vector3& v2) const {
        bool b = true;
        b = b & (this->base[0] == v2.base[0]);
        b = b & (this->base[1] == v2.base[1]);
        b = b & (this->base[2] == v2.base[2]);
        return b;
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE bool operator!=(const Vector3& v2) const {
        return !((*this) == v2);
    }
    KEPLER_VECCALL KEPLER_HINT_INLINE real dot(const Vector3& v2) {
        Vector3 v = (*this) * v2;
        return v.base[0] + v.base[1] + v.base[2];
    }
    KEPLER_VECCALL Vector3 cross(const Vector3& v2) {
        Vector3 v;
        v.base[0] = -v2.z();
        v.base[1] = -v2.x();
        v.base[2] = -v2.y();
        Vector3 v3;
        v3.base[0] = v2.y();
        v3.base[1] = v2.z();
        v3.base[2] = v2.x();
        return (v * (*this)) + ((*this) * v3);
    }
    KEPLER_INLINE real lengthSquared() {
        return this->dot((*this));
    }
    KEPLER_HINT_INLINE real length() {
        return squareRoot(this->lengthSquared());
    }
    KEPLER_VECCALL Vector3 normal() const {
        real length = this->length();
        Vector3 v = (*this);
        return v / length;
    }
    KEPLER_VECCALL void normalize() {
        real length = this->length();
        this->base[0] = this->base[0] / length;
        this->base[1] = this->base[1] / length;
        this->base[2] = this->base[2] / length;
    }
    KEPLER_VECCALL void project(const Vector3& v2) {
        Vector v1 = v2.normal();
        real length = this->dot(v2);
        this->base[0] = v1.base[0] * length;
        this->base[1] = v1.base[1] * length;
        this->base[2] = v1.base[2] * length;
    }
    KEPLER_VECCALL Vector3 projection(const Vector3& v2) const {
        Vector v1 = v2.normal();
        real l = this->dot(v2);
        Vector3 result;
        result.base[0] = v1.base[0] * l;
        result.base[1] = v1.base[1] * l;
        result.base[2] = v1.base[2] * l;
        return result;
    }
    KEPLER_VECCALL Vector3 reflect(const Vector3& planeCenter, const Vector3& planeNormal) {
        Vector3 v = (*this) - planeCenter;
        w = v.projection(planeNormal) * 2;
        w -= v;
        return w;
    }
};

typedef struct Vector3 v3f;
