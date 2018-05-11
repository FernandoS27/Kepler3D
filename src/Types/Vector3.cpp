#include "Vector3.h"

KEPLER_INLINE Vector3::Vector3(real x, real y, real z) {
    this->base[0] = x;
    this->base[1] = y;
    this->base[2] = z;
}

KEPLER_INLINE Vector3::Vector3() {
    Vector3(0.f, 0.f, 0.f);
}

KEPLER_INLINE real Vector3::x() const {
    return base[0];
}
KEPLER_INLINE real Vector3::y() const {
    return base[1];
}
KEPLER_INLINE real Vector3::z() const {
    return base[2];
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 Vector3::operator+(const Vector3& v2) const {
    Vector3 v;
    v.base[0] = this->base[0] + v2.base[0];
    v.base[1] = this->base[1] + v2.base[1];
    v.base[2] = this->base[2] + v2.base[2];
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& Vector3::operator+=(const Vector3& v2) {
    this->base[0] = this->base[0] + v2.base[0];
    this->base[1] = this->base[1] + v2.base[1];
    this->base[2] = this->base[2] + v2.base[2];
    return *this;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 Vector3::operator-(const Vector3& v2) const {
    Vector3 v;
    v.base[0] = this->base[0] - v2.base[0];
    v.base[1] = this->base[1] - v2.base[1];
    v.base[2] = this->base[2] - v2.base[2];
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& Vector3::operator-=(const Vector3& v2) {
    this->base[0] = this->base[0] - v2.base[0];
    this->base[1] = this->base[1] - v2.base[1];
    this->base[2] = this->base[2] - v2.base[2];
    return *this;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 Vector3::operator*(const Vector3& v2) const {
    Vector3 v;
    v.base[0] = this->base[0] * v2.base[0];
    v.base[1] = this->base[1] * v2.base[1];
    v.base[2] = this->base[2] * v2.base[2];
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& Vector3::operator*=(const Vector3& v2) {
    this->base[0] = this->base[0] * v2.base[0];
    this->base[1] = this->base[1] * v2.base[1];
    this->base[2] = this->base[2] * v2.base[2];
    return *this;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 Vector3::operator*(real s) const {
    Vector3 v;
    v.base[0] = this->base[0] * s;
    v.base[1] = this->base[1] * s;
    v.base[2] = this->base[2] * s;
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3 Vector3::operator*(int s) const {
    Vector3 v;
    v.base[0] = this->base[0] * (real)s;
    v.base[1] = this->base[1] * (real)s;
    v.base[2] = this->base[2] * (real)s;
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& Vector3::operator*=(real s) {
    this->base[0] = this->base[0] * s;
    this->base[1] = this->base[1] * s;
    this->base[2] = this->base[2] * s;
    return *this;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector3& Vector3::operator*=(int s) {
    this->base[0] = this->base[0] * (real)s;
    this->base[1] = this->base[1] * (real)s;
    this->base[2] = this->base[2] * (real)s;
    return *this;
}
KEPLER_VECCALL KEPLER_HINT_INLINE bool Vector3::operator==(const Vector3& v2) const {
    bool b = true;
    b = b & (this->base[0] == v2.base[0]);
    b = b & (this->base[1] == v2.base[1]);
    b = b & (this->base[2] == v2.base[2]);
    return b;
}
KEPLER_VECCALL KEPLER_HINT_INLINE bool Vector3::operator!=(const Vector3& v2) const {
    return !((*this) == v2);
}
KEPLER_VECCALL KEPLER_HINT_INLINE real Vector3::dot(const Vector3& v2) const {
    Vector3 v = (*this) * v2;
    return v.base[0] + v.base[1] + v.base[2];
}
KEPLER_VECCALL Vector3 Vector3::cross(const Vector3& v2) const {
    Vector3 v;
    v.base[0] = this->y() * v2.z() - this->z() * v2.y();
    v.base[1] = this->z() * v2.x() - this->x() * v2.z();
    v.base[2] = this->x() * v2.y() - this->y() * v2.x();
    return v;
}
KEPLER_INLINE real Vector3::lengthSquared() const {
    return this->dot((*this));
}
KEPLER_HINT_INLINE real Vector3::length() const {
    return Math::SquareRoot(this->lengthSquared());
}
KEPLER_VECCALL Vector3 Vector3::normal() const {
    real length = this->length();
    Vector3 v = (*this);
    return v * (real(1.f) / length);
}
KEPLER_VECCALL void Vector3::normalize() {
    real length = this->length();
    this->base[0] = this->base[0] / length;
    this->base[1] = this->base[1] / length;
    this->base[2] = this->base[2] / length;
}
KEPLER_VECCALL void Vector3::project(const Vector3& v2) {
    Vector3 v1 = v2.normal();
    real length = this->dot(v2);
    this->base[0] = v1.base[0] * length;
    this->base[1] = v1.base[1] * length;
    this->base[2] = v1.base[2] * length;
}
KEPLER_VECCALL Vector3 Vector3::projection(const Vector3& v2) const {
    Vector3 v1 = v2.normal();
    real l = this->dot(v2);
    Vector3 result;
    result.base[0] = v1.base[0] * l;
    result.base[1] = v1.base[1] * l;
    result.base[2] = v1.base[2] * l;
    return result;
}
KEPLER_VECCALL Vector3 Vector3::reflect(const Vector3& planeCenter, const Vector3& planeNormal) {
    Vector3 v = (*this) - planeCenter;
    Vector3 w = v.projection(planeNormal) * 2;
    w -= v;
    return w;
}
