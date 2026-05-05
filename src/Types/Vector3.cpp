#include <cstring>
#include "Types/Vector3.h"
#include "Types/Vector4.h"

#ifdef __GNUC__
#pragma GCC push_options
#pragma GCC optimize("-ftree-vectorize")
#endif

namespace Kepler3D {

Vector3::Vector3(real x, real y, real z) {
    this->base[0] = x;
    this->base[1] = y;
    this->base[2] = z;
    this->base[3] = 0.f;
}

Vector3::Vector3() {
    const float v[] = {0.f, 0.f, 0.f, 0.f};
    std::memcpy(base, v, sizeof(real) * 4);
}

Vector3::Vector3(real newBase[4]) {
    std::memcpy(base, newBase, sizeof(real) * 4);
}

Vector3::Vector3(const Vector3& v) {
    std::memcpy(base, v.base, sizeof(real) * 4);
}

Vector3::Vector3(const Vector4& v) {
    std::memcpy(base, v.base, sizeof(real) * 4);
}

KEPLER_VECCALL Vector3 Vector3::operator+(const Vector3& v2) const {
    Vector3 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] + v2.base[i];
    return v;
}

KEPLER_VECCALL Vector3& Vector3::operator+=(const Vector3& v2) {
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] + v2.base[i];
    return *this;
}

KEPLER_VECCALL Vector3 Vector3::operator-(const Vector3& v2) const {
    Vector3 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] - v2.base[i];
    return v;
}

KEPLER_VECCALL Vector3 Vector3::operator-() const {
    Vector3 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = -this->base[i];
    return v;
}

KEPLER_VECCALL Vector3& Vector3::operator-=(const Vector3& v2) {
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] - v2.base[i];
    return *this;
}

KEPLER_VECCALL Vector3 Vector3::operator*(const Vector3& v2) const {
    Vector3 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] * v2.base[i];
    return v;
}

KEPLER_VECCALL Vector3& Vector3::operator*=(const Vector3& v2) {
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] * v2.base[i];
    return *this;
}

KEPLER_VECCALL Vector3 Vector3::operator*(real s) const {
    Vector3 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] * s;
    return v;
}

KEPLER_VECCALL Vector3 operator*(real s, const Vector3 v) {
    return v * s;
}

KEPLER_VECCALL Vector3 Vector3::operator*(int s) const {
    Vector3 v;
    for (u32 i = 0; i != 4; i++)
        v.base[i] = this->base[i] * (real)s;
    return v;
}

KEPLER_VECCALL Vector3& Vector3::operator*=(real s) {
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] * s;
    return *this;
}

KEPLER_VECCALL Vector3& Vector3::operator*=(int s) {
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] * (real)s;
    return *this;
}

KEPLER_VECCALL bool Vector3::operator==(const Vector3& v2) const {
    bool b = true;
    for (u32 i = 0; i != 4; i++)
        b = b & (this->base[i] == v2.base[i]);
    return b;
}

KEPLER_VECCALL bool Vector3::operator!=(const Vector3& v2) const {
    return !((*this) == v2);
}

KEPLER_VECCALL Vector3& Vector3::operator=(const Vector3& other) {
    std::memcpy(base, other.base, sizeof(real) * 4);
    return *this;
}

KEPLER_VECCALL bool Vector3::similar(const Vector3& v2) {
    bool b = true;
    for (u32 i = 0; i != 3; i++)
        b = b & Math::AreSimilar(this->base[i], v2.base[i]);
    return b;
}

KEPLER_VECCALL real Vector3::dot(const Vector3& v2) const {
    Vector3 v = (*this) * v2;
    real sum = 0.f;
    for (u32 i = 0; i != 4; i++)
        sum += v.base[i];
    return sum;
}

#if defined(__GNUC__) && !defined(__clang__)
// Optimized cross product on gcc, sadly clang messes up with shuffles.
// Should generate adecuate SIMD assembly on both x86-64 and ARM64
KEPLER_VECCALL Vector3 Vector3::cross(const Vector3& v2) const {
    Vector3 a_yzx;
    a_yzx.base[0] = base[1];
    a_yzx.base[1] = base[2];
    a_yzx.base[2] = base[0];
    a_yzx.base[3] = base[3];
    Vector3 b_yzx;
    b_yzx.base[0] = v2.base[1];
    b_yzx.base[1] = v2.base[2];
    b_yzx.base[2] = v2.base[0];
    b_yzx.base[3] = v2.base[3];
    Vector3 m1, m2;
    for (unsigned int i = 0; i < 4; i++)
        m1.base[i] = base[i] * b_yzx.base[i];
    for (unsigned int i = 0; i < 4; i++)
        m2.base[i] = v2.base[i] * a_yzx.base[i];
    Vector3 s;
    for (unsigned int i = 0; i < 4; i++)
        s.base[i] = m1.base[i] - m2.base[i];
    Vector3 result;
    result.base[0] = s.base[1];
    result.base[1] = s.base[2];
    result.base[2] = s.base[0];
    result.base[3] = s.base[3];
    return result;
}
#else
KEPLER_VECCALL Vector3 Vector3::cross(const Vector3& v2) const {
    Vector3 v;
    v.base[0] = this->y() * v2.z() - this->z() * v2.y();
    v.base[1] = this->z() * v2.x() - this->x() * v2.z();
    v.base[2] = this->x() * v2.y() - this->y() * v2.x();
    return v;
}
#endif

KEPLER_VECCALL Vector3 Vector3::min(const Vector3& v2) const {
    Vector3 v;
    for (u32 i = 0; i < 4; i++)
        v.base[i] = Math::Min(base[i], v2.base[i]);
    return v;
}

KEPLER_VECCALL Vector3 Vector3::max(const Vector3& v2) const {
    Vector3 v;
    for (u32 i = 0; i < 4; i++)
        v.base[i] = Math::Max(base[i], v2.base[i]);
    return v;
}

KEPLER_VECCALL Vector3 Vector3::abs() const {
    Vector3 v;
    for (u32 i = 0; i < 4; i++)
        v.base[i] = Math::Abs(base[i]);
    return v;
}

KEPLER_VECCALL void Vector3::swap(Vector3& v2) {
    Vector3 tmp;
    std::memcpy(tmp.base, base, sizeof(real) * 4);
    std::memcpy(base, v2.base, sizeof(real) * 4);
    std::memcpy(v2.base, tmp.base, sizeof(real) * 4);
}

real Vector3::lengthSquared() const {
    return this->dot((*this));
}

real Vector3::length() const {
    return Math::SquareRoot(this->lengthSquared());
}

real Vector3::angleBetween(const Vector3& v2) {
    const real dividend = Math::SquareRoot(this->lengthSquared() * v2.lengthSquared());
    return Math::Acos(this->dot(v2) / dividend);
}

// from: https://github.com/chandlerprall/GoblinPhysics/blob/master/src/classes/Math/Vector3.js
KEPLER_VECCALL void Vector3::findOrthogonal(Vector3& v1, Vector3& v2) {
    if (Math::Abs(this->z()) > 0.7071067811865476) {
        // choose p in y-z plane
        real a = -this->y() * this->y() + this->z() * this->z();
        real k = 1.f / Math::SquareRoot(a);
        v1[0] = 0.f;
        v1[1] = -this->z() * k;
        v1[2] = this->y() * k;
        // set q = n x p
        v2[0] = a * k;
        v2[1] = -this->x() * v1.z();
        v2[2] = this->x() * v1.y();
    } else {
        // choose p in x-y plane
        real a = this->x() * this->x() + this->y() * this->y();
        real k = 1 / Math::SquareRoot(a);
        v1[0] = -this->y() * k;
        v1[1] = this->x() * k;
        v1[2] = 0.f;
        // set q = n x p
        v2[0] = -this->z() * v1.y();
        v2[1] = this->z() * v1.x();
        v2[2] = a * k;
    }
}

KEPLER_VECCALL Vector3 Vector3::normal() const {
    const real length = this->length();
    Vector3 v = (*this);
    return v * (real(1.f) / length);
}

KEPLER_VECCALL void Vector3::normalize() {
    const real length = this->length();
    for (u32 i = 0; i != 4; i++)
        this->base[i] = this->base[i] / length;
}

KEPLER_VECCALL void Vector3::project(const Vector3& v2) {
    Vector3 v1 = v2.normal();
    const real length = this->dot(v2);
    for (u32 i = 0; i != 4; i++)
        this->base[i] = v1.base[i] * length;
}

KEPLER_VECCALL Vector3 Vector3::projection(const Vector3& v2) const {
    return v2.normal() * this->dot(v2);
}

KEPLER_VECCALL Vector3 Vector3::reflect(const Vector3& planeCenter, const Vector3& planeNormal) {
    Vector3 v = (*this) - planeCenter;
    Vector3 w = v.projection(planeNormal) * 2;
    w -= v;
    return w;
}

std::ostream& operator<<(std::ostream& os, const Vector3& v) {
    os << "[ " << v.x() << ", " << v.y() << ", " << v.z() << " ]";
    return os;
}

} // namespace Kepler3D

#ifdef __GNUC__
#pragma GCC pop_options
#endif
