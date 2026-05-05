
#include <cstring>
#include "Types/Quaternion.h"
#include "Types/Vector4.h"

#ifdef __GNUC__
#pragma GCC push_options
#pragma GCC optimize("-ftree-vectorize")
#endif

namespace Kepler3D {

Quaternion::Quaternion() {
    this->base[0] = 0.f;
    this->base[1] = 0.f;
    this->base[2] = 0.f;
    this->base[3] = 1.f;
}

Quaternion::Quaternion(real x, real y, real z, real w) {
    this->base[0] = x;
    this->base[1] = y;
    this->base[2] = z;
    this->base[3] = w;
}

Quaternion::Quaternion(real cons[4]) {
    this->base[0] = cons[0];
    this->base[1] = cons[1];
    this->base[2] = cons[2];
    this->base[3] = cons[3];
}

Quaternion::Quaternion(Vector3 v2, real w) {
    // Angle Axis to Quaternion
    real half = w / 2;
    real s = Math::Sin(half);
    this->base[0] = v2.x() * s;
    this->base[1] = v2.y() * s;
    this->base[2] = v2.z() * s;
    this->base[3] = Math::Cos(half);
}

Quaternion::Quaternion(Vector4 v2) {
    this->base[0] = v2.x();
    this->base[1] = v2.y();
    this->base[2] = v2.z();
    this->base[3] = v2.w();
}

// Hamiltonian product
KEPLER_VECCALL Quaternion Quaternion::operator*(const Quaternion& v2) const {
    Quaternion q;
    q.base[0] = this->w() * v2.x() + this->x() * v2.w() + this->y() * v2.z() - this->z() * v2.y();
    q.base[1] = this->w() * v2.y() - this->x() * v2.z() + this->y() * v2.w() + this->z() * v2.x();
    q.base[2] = this->w() * v2.z() + this->x() * v2.y() - this->y() * v2.x() + this->z() * v2.w();
    q.base[3] = this->w() * v2.w() - this->x() * v2.x() - this->y() * v2.y() - this->z() * v2.z();
    return q;
}

KEPLER_VECCALL Quaternion Quaternion::operator*(real s) const {
    Quaternion v;
    v.base[0] = this->base[0] * s;
    v.base[1] = this->base[1] * s;
    v.base[2] = this->base[2] * s;
    v.base[3] = this->base[3] * s;
    return v;
}

KEPLER_VECCALL Quaternion& Quaternion::operator*=(const Quaternion& v2) {
    this->base[0] =
        this->w() * v2.x() + this->x() * v2.w() + this->y() * v2.z() - this->z() * v2.y();
    this->base[1] =
        this->w() * v2.y() - this->x() * v2.z() + this->y() * v2.w() + this->z() * v2.x();
    this->base[2] =
        this->w() * v2.z() + this->x() * v2.y() - this->y() * v2.x() + this->z() * v2.w();
    this->base[3] =
        this->w() * v2.w() - this->x() * v2.x() - this->y() * v2.y() - this->z() * v2.z();
    return *this;
}

KEPLER_VECCALL Quaternion Quaternion::conjugate() const {
    Quaternion q = (*this);
    q.base[0] = -q.base[0];
    q.base[1] = -q.base[1];
    q.base[2] = -q.base[2];
    return q;
}

KEPLER_VECCALL Quaternion Quaternion::reciprocal() const {
    Quaternion q = this->conjugate();
    return q * (real(1.f) / this->lengthSquared());
}

// from: https://gamedev.stackexchange.com/questions/28395/rotating-vector3-by-a-quaternion
/*
KEPLER_VECCALL Vector3 Quaternion::rotate(const Vector3& v) const {
    Vector3 u = (Vector3)(*this);
    real s = this->w();
    Vector3 w = u.cross(v);
    return u * 2.0f * u.dot(v) + v * (s * s - u.dot(u)) + w * 2.0f * s;
}
*/
KEPLER_VECCALL Vector3 Quaternion::rotate(const Vector3& v) const {
    Quaternion q = (Quaternion)(v);
    q.base[3] = 1.f;
    Quaternion r = ((*this) * q) * this->conjugate();
    return Vector3(r);
}

// From Millington, Ian. Game physics engine development. CRC Press, 2007.
// page 190.
void Quaternion::addScaledVector(const Vector3& vector, real scale) {
    Quaternion q(vector.x() * scale, vector.y() * scale, vector.z() * scale, 0.f);
    q *= *this;
    base[0] += q.base[0] * ((real)0.5);
    base[1] += q.base[1] * ((real)0.5);
    base[2] += q.base[2] * ((real)0.5);
    base[3] += q.base[3] * ((real)0.5);
    normalize();
}

Quaternion Quaternion::fromEulerAngles(real pitch, real roll, real yaw) {
    Quaternion q;
    // Abbreviations for the various angular functions
    real cy = Math::Cos(yaw * 0.5f);
    real sy = Math::Sin(yaw * 0.5f);
    real cr = Math::Cos(roll * 0.5f);
    real sr = Math::Sin(roll * 0.5f);
    real cp = Math::Cos(pitch * 0.5f);
    real sp = Math::Sin(pitch * 0.5f);

    q.base[3] = cy * cr * cp + sy * sr * sp;
    q.base[0] = cy * sr * cp - sy * cr * sp;
    q.base[1] = cy * cr * sp + sy * sr * cp;
    q.base[2] = sy * cr * cp - cy * sr * sp;
    return q;
}

} // namespace Kepler3D

#ifdef __GNUC__
#pragma GCC pop_options
#endif
