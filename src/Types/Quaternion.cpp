
#include "Types/Quaternion.h"
#include "Types/Vector4.h"

Quaternion::Quaternion() {
    this->base[0] = 0.f;
    this->base[1] = 0.f;
    this->base[2] = 0.f;
    this->base[3] = 0.f;
}

Quaternion::Quaternion(real cons[4]) {
    this->base[0] = cons[0];
    this->base[1] = cons[1];
    this->base[2] = cons[2];
    this->base[3] = cons[3];
}

Quaternion::Quaternion(Vector3 v2, real w)
{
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
KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion Quaternion::operator*(const Quaternion& v2) const {
    Quaternion q;
    q.base[0] = this->w() * v2.x() + this->x() * v2.w() + this->y() * v2.z() - this->z() * v2.y();
    q.base[1] = this->w() * v2.y() - this->x() * v2.z() + this->y() * v2.w() + this->z() * v2.x();
    q.base[2] = this->w() * v2.z() + this->x() * v2.y() - this->y() * v2.x() + this->z() * v2.w();
    q.base[3] = this->w() * v2.w() - this->x() * v2.x() - this->y() * v2.y() - this->z() * v2.z();
    return q;
}

KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion Quaternion::operator*(real s) const {
    Quaternion v;
    v.base[0] = this->base[0] * s;
    v.base[1] = this->base[1] * s;
    v.base[2] = this->base[2] * s;
    v.base[3] = this->base[3] * s;
    return v;
}

KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion& Quaternion::operator*=(const Quaternion& v2) {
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

KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion Quaternion::conjugate() const {
    Quaternion q = (*this);
    q.base[0] = -q.base[0];
    q.base[1] = -q.base[1];
    q.base[2] = -q.base[2];
    return q;
}

KEPLER_VECCALL KEPLER_HINT_INLINE Quaternion Quaternion::reciprocal() const {
    Quaternion q = this->conjugate();
    return q * (real(1.f) / this->lengthSquared());
}
