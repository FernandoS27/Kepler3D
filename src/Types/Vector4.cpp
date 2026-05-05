#include <cstring>
#include "Types/Quaternion.h"
#include "Types/Vector4.h"

#ifdef __GNUC__
#pragma GCC push_options
#pragma GCC optimize("-ftree-vectorize")
#endif

namespace Kepler3D {

Vector4::Vector4(const real cons[4]) {
    std::memcpy(base, cons, sizeof(real) * 4);
}

Vector4::Vector4(real x, real y, real z, real w) {
    this->base[0] = x;
    this->base[1] = y;
    this->base[2] = z;
    this->base[3] = w;
}

Vector4::Vector4() {
    const real arr[4] = {0.f, 0.f, 0.f, 0.f};
    std::memcpy(base, arr, sizeof(real) * 4);
}

Vector4::Vector4(Vector3 v2, real w) {
    this->base[0] = v2.x();
    this->base[1] = v2.y();
    this->base[2] = v2.z();
    this->base[3] = w;
}

Vector4::Vector4(const Vector4& v2) {
    std::memcpy(base, v2.base, sizeof(real) * 4);
}

Vector4::Vector4(const Vector3& v2) {
    std::memcpy(base, v2.base, sizeof(real) * 4);
}

KEPLER_VECCALL Vector4 Vector4::operator+(const Vector4& v2) const {
    Vector4 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] + v2.base[i];
    return v;
}

KEPLER_VECCALL Vector4& Vector4::operator+=(const Vector4& v2) {
    for (u32 i = 0; i != 4; i++)
        this->base[0] = this->base[0] + v2.base[0];
    return *this;
}

KEPLER_VECCALL Vector4 Vector4::operator-(const Vector4& v2) const {
    Vector4 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] - v2.base[i];
    return v;
}

KEPLER_VECCALL Vector4 Vector4::operator-() const {
    Vector4 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = -this->base[i];
    return v;
}

KEPLER_VECCALL Vector4& Vector4::operator-=(const Vector4& v2) {
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] - v2.base[i];
    return *this;
}

KEPLER_VECCALL Vector4 Vector4::operator*(const Vector4& v2) const {
    Vector4 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] * v2.base[i];
    return v;
}

KEPLER_VECCALL Vector4& Vector4::operator*=(const Vector4& v2) {
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] * v2.base[i];
    return *this;
}

KEPLER_VECCALL Vector4 Vector4::operator*(real s) const {
    Vector4 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] * s;
    return v;
}

KEPLER_VECCALL Vector4 Vector4::operator*(int s) const {
    Vector4 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] * (real)s;
    return v;
}

KEPLER_VECCALL Vector4& Vector4::operator*=(real s) {
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] * s;
    return *this;
}

KEPLER_VECCALL Vector4& Vector4::operator*=(int s) {
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] * (real)s;
    return *this;
}

KEPLER_VECCALL Vector4 Vector4::operator/(real s) const {
    Vector4 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] / s;
    return v;
}

KEPLER_VECCALL bool Vector4::operator==(const Vector4& v2) const {
    bool b = true;
    for (u32 i = 0; i != 4; i++)
        b = b & (this->base[i] == v2.base[i]);
    return b;
}

KEPLER_VECCALL bool Vector4::operator!=(const Vector4& v2) const {
    return !((*this) == v2);
}

KEPLER_VECCALL Vector4& Vector4::operator=(const Vector4& other) {
    std::memcpy(base, other.base, sizeof(real) * 4);
    return *this;
}

KEPLER_VECCALL bool Vector4::similar(const Vector4& v2) {
    bool b = true;
    for (u32 i = 0; i != 4; i++)
        b = b & Math::AreSimilar(this->base[i], v2.base[i]);
    return b;
}

KEPLER_VECCALL real Vector4::dot(const Vector4& v2) const {
    Vector4 v = (*this) * v2;
    real sum = 0.f;
    for (u32 i = 0; i != 4; i++)
        sum += v.base[i];
    return sum;
}

real Vector4::lengthSquared() const {
    return this->dot((*this));
}

real Vector4::length() const {
    return Math::SquareRoot(this->lengthSquared());
}

KEPLER_VECCALL Vector4 Vector4::normal() const {
    real Length = length();
    Vector4 v(*this);
    return v / Length;
}

KEPLER_VECCALL void Vector4::normalize() {
    real length = this->length();
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] / length;
}

KEPLER_VECCALL void Vector4::project(const Vector4& v2) {
    Vector4 v1 = v2.normal();
    real length = this->dot(v2);
    for (u32 i = 0; i != 4; i++)
        this->base[i] = v1.base[i] * length;
}

KEPLER_VECCALL Vector4 Vector4::projection(const Vector4& v2) const {
    Vector4 v1 = v2.normal();
    real l = this->dot(v2);
    Vector4 result;
    for (u32 i = 0; i != 4; i++)
        result.base[i] = v1.base[i] * l;
    return result;
}

KEPLER_VECCALL Vector4 Vector4::reflect(const Vector4& planeCenter, const Vector4& planeNormal) {
    Vector4 v = (*this) - planeCenter;
    Vector4 v2 = v.projection(planeNormal) * (int)2;
    v2 -= v;
    return v2;
}

std::ostream& operator<<(std::ostream& os, const Vector4& v) {
    os << "[ " << v.x() << ", " << v.y() << ", " << v.z() << ", " << v.w() << " ]";
    return os;
}

} // namespace Kepler3D

#ifdef __GNUC__
#pragma GCC pop_options
#endif
