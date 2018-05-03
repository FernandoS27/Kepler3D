
#include "Quaternion.h"
#include "Vector4.h"

Vector4::Vector4(real[4] cons) {
    this->base[0] = cons[0];
    this->base[1] = cons[1];
    this->base[2] = cons[2];
    this->base[3] = cons[3];
}
Vector4::Vector4(float[4] cons) {
    this->base[0] = (real)cons[0];
    this->base[1] = (real)cons[1];
    this->base[2] = (real)cons[2];
    this->base[3] = (real)cons[3];
}
Vector4::Vector4(Vector3 v2, real w) {
    this->base[0] = v2.x();
    this->base[1] = v2.y();
    this->base[2] = v2.z();
    this->base[3] = w;
}
Vector4::Vector4(Vector3 v2, float w) {
    this->base[0] = v2.x();
    this->base[1] = v2.y();
    this->base[2] = v2.z();
    this->base[3] = (real)w;
}
Vector4::Vector4(Vector4 v2) {
    this->base[0] = v2.x();
    this->base[1] = v2.y();
    this->base[2] = v2.z();
    this->base[3] = v2.w();
}
Vector4::Vector4(Quaternion v2) {
    this->base[0] = v2.x();
    this->base[1] = v2.y();
    this->base[2] = v2.z();
    this->base[3] = v2.w();
}
KEPLER_INLINE real Vector4::x() const {
    return base[0];
}
KEPLER_INLINE real Vector4::y() const {
    return base[1];
}
KEPLER_INLINE real Vector4::z() const {
    return base[2];
}
KEPLER_INLINE real Vector4::w() const {
    return base[3];
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 Vector4::operator+(const Vector4& v2) const {
    Vector4 v;
    v[0] = this->base[0] + v2.base[0];
    v[1] = this->base[1] + v2.base[1];
    v[2] = this->base[2] + v2.base[2];
    v[3] = this->base[3] + v2.base[3];
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& Vector4::operator+=(const Vector4& v2) {
    this->base[0] = this->base[0] + v2.base[0];
    this->base[1] = this->base[1] + v2.base[1];
    this->base[2] = this->base[2] + v2.base[2];
    this->base[3] = this->base[3] + v2.base[3];
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 Vector4::operator-(const Vector4& v2) const {
    Vector4 v;
    v[0] = this->base[0] - v2.base[0];
    v[1] = this->base[1] - v2.base[1];
    v[2] = this->base[2] - v2.base[2];
    v[3] = this->base[3] - v2.base[3];
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& Vector4::operator-=(const Vector4& v2) {
    this->base[0] = this->base[0] - v2.base[0];
    this->base[1] = this->base[1] - v2.base[1];
    this->base[2] = this->base[2] - v2.base[2];
    this->base[3] = this->base[3] - v2.base[3];
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 Vector4::operator*(const Vector4& v2) const {
    Vector4 v;
    v[0] = this->base[0] * v2.base[0];
    v[1] = this->base[1] * v2.base[1];
    v[2] = this->base[2] * v2.base[2];
    v[3] = this->base[3] * v2.base[3];
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& Vector4::operator*=(const Vector4& v2) {
    this->base[0] = this->base[0] * v2.base[0];
    this->base[1] = this->base[1] * v2.base[1];
    this->base[2] = this->base[2] * v2.base[2];
    this->base[3] = this->base[3] * v2.base[3];
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 Vector4::operator*(real s) const {
    Vector4 v;
    v[0] = this->base[0] * s;
    v[1] = this->base[1] * s;
    v[2] = this->base[2] * s;
    v[3] = this->base[3] * s;
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4 Vector4::operator*(int s) const {
    Vector4 v;
    v[0] = this->base[0] * (real)s;
    v[1] = this->base[1] * (real)s;
    v[2] = this->base[2] * (real)s;
    v[3] = this->base[3] * (real)s;
    return v;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& Vector4::operator*=(real s) {
    this->base[0] = this->base[0] * s;
    this->base[1] = this->base[1] * s;
    this->base[2] = this->base[2] * s;
    this->base[3] = this->base[3] * s;
}
KEPLER_VECCALL KEPLER_HINT_INLINE Vector4& Vector4::operator*=(int s) {
    this->base[0] = this->base[0] * (real)s;
    this->base[1] = this->base[1] * (real)s;
    this->base[2] = this->base[2] * (real)s;
    this->base[3] = this->base[3] * (real)s;
}
KEPLER_VECCALL KEPLER_HINT_INLINE bool Vector4::operator==(const Vector4& v2) const {
    bool b = true;
    b = b & (this->base[0] == v2.base[0]);
    b = b & (this->base[1] == v2.base[1]);
    b = b & (this->base[2] == v2.base[2]);
    b = b & (this->base[3] == v2.base[3]);
    return b;
}
KEPLER_VECCALL KEPLER_HINT_INLINE bool Vector4::operator!=(const Vector4& v2) const {
    return !((*this) == v2);
}
KEPLER_VECCALL KEPLER_HINT_INLINE real Vector4::dot(const Vector4& v2) {
    Vector4 v = (*this) * v2;
    return v.base[0] + v.base[1] + v.base[2] + v.base[3];
}
KEPLER_INLINE real Vector4::lengthSquared() {
    return this->dot((*this));
}
KEPLER_HINT_INLINE real Vector4::length() {
    return Math::SquareRoot(this->lengthSquared());
}
KEPLER_VECCALL Vector4 Vector4::normal() const {
    real length = this->length();
    Vector4 v = (*this);
    return v / length;
}
KEPLER_VECCALL void Vector4::normalize() {
    real length = this->length();
    this->base[0] = this->base[0] / length;
    this->base[1] = this->base[1] / length;
    this->base[2] = this->base[2] / length;
    this->base[3] = this->base[3] / length;
}
KEPLER_VECCALL void Vector4::project(const Vector4& v2) {
    Vector v1 = v2.normal();
    real length = this->dot(v2);
    this->base[0] = v1.base[0] * length;
    this->base[1] = v1.base[1] * length;
    this->base[2] = v1.base[2] * length;
    this->base[3] = v1.base[3] * length;
}
KEPLER_VECCALL Vector4 Vector4::projection(const Vector4& v2) const {
    Vector v1 = v2.normal();
    real l = this->dot(v2);
    Vector4 result;
    result.base[0] = v1.base[0] * l;
    result.base[1] = v1.base[1] * l;
    result.base[2] = v1.base[2] * l;
    result.base[3] = v1.base[3] * l;
    return result;
}
KEPLER_VECCALL Vector4 Vector4::reflect(const Vector4& planeCenter, const Vector4& planeNormal) {
    Vector4 v = (*this) - planeCenter;
    w = v.projection(planeNormal) * (int)2;
    w -= v;
    return w;
}
