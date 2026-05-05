
#include <cstring>
#include <utility>
#include "Types/Matrix44.h"

#ifdef __GNUC__
#pragma GCC push_options
#pragma GCC optimize("-ftree-vectorize")
#endif

namespace Kepler3D {

Matrix44::Matrix44() {
    const real zero[16] = {}; // zero initialization.
    std::memcpy(base, zero, sizeof(real) * 4 * 4);
}

Matrix44::Matrix44(real newBase[4][4]) {
    std::memcpy(base, newBase, sizeof(real) * 4 * 4);
}

Matrix44::Matrix44(real row1[4], real row2[4], real row3[4], real row4[4]) {
    std::memcpy(base[0], row1, sizeof(real) * 4);
    std::memcpy(base[1], row2, sizeof(real) * 4);
    std::memcpy(base[2], row3, sizeof(real) * 4);
    std::memcpy(base[3], row4, sizeof(real) * 4);
}

Matrix44::Matrix44(const Vector3& p, const Quaternion& r) {
    transform(p, r);
}

Matrix44::Matrix44(const Vector3& position, const Quaternion& rotation, const Vector3& scale) {
    transform(position, rotation, scale);
}

Matrix44::Matrix44(const Matrix44& m2) {
    std::memcpy(base, m2.base, sizeof(real) * 4 * 4);
}

KEPLER_VECCALL void Matrix44::access(const real** p) const {
    (*p) = const_cast<const real*>(&base[0][0]);
}

KEPLER_VECCALL Vector4 Matrix44::row(u32 which) const {
    Vector4 v(base[which % 4]);
    return v;
}

KEPLER_VECCALL void Matrix44::assignRow(u32 which, const Vector4& v) {
    std::memcpy(base[which % 4], v.base, sizeof(real) * 4);
}

KEPLER_VECCALL void Matrix44::assignRow(u32 which, const real row[4]) {
    std::memcpy(base[which % 4], row, sizeof(real) * 4);
}

KEPLER_VECCALL Matrix44 Matrix44::operator+(const Matrix44& v2) const {
    Matrix44 m;
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++) {
            m.base[i][j] = base[i][j] + v2.base[i][j];
        }
    return m;
}

KEPLER_VECCALL Matrix44& Matrix44::operator+=(const Matrix44& v2) {
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++) {
            this->base[i][j] = this->base[i][j] + v2.base[i][j];
        }
    return (*this);
}

KEPLER_VECCALL Matrix44 Matrix44::operator-(const Matrix44& v2) const {
    Matrix44 m;
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++) {
            m.base[i][j] = base[i][j] - v2.base[i][j];
        }
    return m;
}

KEPLER_VECCALL Matrix44& Matrix44::operator-=(const Matrix44& v2) {
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++) {
            this->base[i][j] = this->base[i][j] - v2.base[i][j];
        }
    return (*this);
}

KEPLER_VECCALL Matrix44 Matrix44::operator*(const Matrix44& v2) const {
    Matrix44 m;
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++)
            for (u32 k = 0; k < 4; k++) {
                m.base[i][j] += base[i][k] * v2.base[k][j];
            }
    return m;
}

KEPLER_VECCALL Matrix44& Matrix44::operator*=(const Matrix44& v2) {
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++)
            for (u32 k = 0; k < 4; k++) {
                this->base[i][j] = base[i][k] * v2.base[k][j];
            }
    return (*this);
}

KEPLER_VECCALL Matrix44 Matrix44::operator*(real s) const {
    Matrix44 m;
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++) {
            m.base[i][j] = base[i][j] * s;
        }
    return m;
}

KEPLER_VECCALL Matrix44 Matrix44::operator*(int s) const {
    Matrix44 m;
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++) {
            m.base[i][j] = base[i][j] * (real)s;
        }
    return m;
}

KEPLER_VECCALL Vector4 Matrix44::operator*(const Vector4& v) const {
    Vector4 v2;
    for (u32 i = 0; i < 4; i++) {
        real sum = 0.f;
        for (u32 j = 0; j < 4; j++) {
            sum += base[i][j] * v.base[j];
        }
        v2.base[i] = sum;
    }
    return v2;
}

KEPLER_VECCALL Vector3 Matrix44::operator*(const Vector3& v) const {
    Vector3 v2;
    Vector3 v3 = v;
    v3.base[3] = 1.f;
    for (u32 i = 0; i < 3; i++) {
        real sum = 0.f;
        for (u32 j = 0; j < 4; j++) {
            sum += base[i][j] * v3.base[j];
        }
        v2.base[i] = sum;
    }
    v2.base[3] = 0.f;
    return v2;
}

KEPLER_VECCALL Matrix44& Matrix44::operator*=(real s) {
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++) {
            this->base[i][j] = this->base[i][j] * s;
        }
    return (*this);
}

KEPLER_VECCALL Matrix44& Matrix44::operator*=(int s) {
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++) {
            this->base[i][j] = this->base[i][j] * (real)s;
        }
    return (*this);
}

KEPLER_VECCALL bool Matrix44::similar(const Matrix44& m2) {
    bool b = true;
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++)
            b = b & Math::AreSimilar(base[i][j], m2.base[i][j]);
    return b;
}

KEPLER_VECCALL Matrix44 Matrix44::clone() {
    Matrix44 m;
    std::memcpy(m.base, base, sizeof(real) * 4 * 4);
    return m;
}

KEPLER_VECCALL void Matrix44::transform(const Vector3& p, const Quaternion& r) {
    base[0][0] = 1.f - 2.f * (r.y() * r.y() + r.z() * r.z());
    base[0][1] = 2.f * (r.x() * r.y() - r.z() * r.w());
    base[0][2] = 2.f * (r.x() * r.z() + r.y() * r.w());

    base[1][0] = 2.f * (r.x() * r.y() + r.z() * r.w());
    base[1][1] = 1.f - 2.f * (r.x() * r.x() + r.z() * r.z());
    base[1][2] = 2.f * (r.z() * r.y() - r.x() * r.w());

    base[2][0] = 2.f * (r.x() * r.z() - r.y() * r.w());
    base[2][1] = 2.f * (r.z() * r.y() + r.x() * r.w());
    base[2][2] = 1.f - 2.f * (r.x() * r.x() + r.y() * r.y());

    for (u32 i = 0; i < 4; i++)
        base[i][3] = p.base[i];
    const real zero[4] = {};
    std::memcpy(base[3], zero, sizeof(real) * 4);
    base[3][3] = 1.f;
}

KEPLER_VECCALL void Matrix44::transform(const Vector3& position, const Quaternion& rotation,
                                        const Vector3& scale) {
    transform(position, rotation);
    Vector3 scl = scale;
    scl.base[3] = 1.f;
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++)
            base[i][j] = base[i][j] * scl.base[j];
}

KEPLER_VECCALL void Matrix44::decomposeTransform(Vector3& position, Quaternion& rotation,
                                                 Vector3& scale) {
    position = Vector3(base[0][3], base[1][3], base[2][3]);
    real sx = Vector3(base[0][0], base[1][0], base[2][0]).length();
    real sy = Vector3(base[0][1], base[1][1], base[2][1]).length();
    real sz = Vector3(base[0][2], base[1][2], base[2][2]).length();
    scale = Vector3(sx, sy, sz);
    real rotMatrix[3][3];
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++)
            rotMatrix[i][j] = base[i][j] * scale.base[i];
    real qw = Math::SquareRoot(1.f + rotMatrix[0][0] + rotMatrix[1][1] + rotMatrix[2][2]) * 0.5f;
    real w4 = 1 / (4.f * qw);
    rotation = Quaternion(((rotMatrix[2][1] - rotMatrix[1][2]) * w4),
                          ((rotMatrix[0][2] - rotMatrix[2][0]) * w4),
                          ((rotMatrix[1][0] - rotMatrix[0][1]) * w4), qw);
}

bool Matrix44::inverse() {
    real inv[4][4];
    inv[0][0] = base[1][1] * base[2][2] * base[3][3] - base[1][1] * base[2][3] * base[3][2] -
                base[2][1] * base[1][2] * base[3][3] + base[2][1] * base[1][3] * base[3][2] +
                base[3][1] * base[1][2] * base[2][3] - base[3][1] * base[1][3] * base[2][2];

    inv[1][0] = -base[1][0] * base[2][2] * base[3][3] + base[1][0] * base[2][3] * base[3][2] +
                base[2][0] * base[1][2] * base[3][3] - base[2][0] * base[1][3] * base[3][2] -
                base[3][0] * base[1][2] * base[2][3] + base[3][0] * base[1][3] * base[2][2];

    inv[2][0] = base[1][0] * base[2][1] * base[3][3] - base[1][0] * base[2][3] * base[3][1] -
                base[2][0] * base[1][1] * base[3][3] + base[2][0] * base[1][3] * base[3][1] +
                base[3][0] * base[1][1] * base[2][3] - base[3][0] * base[1][3] * base[2][1];

    inv[3][0] = -base[1][0] * base[2][1] * base[3][2] + base[1][0] * base[2][2] * base[3][1] +
                base[2][0] * base[1][1] * base[3][2] - base[2][0] * base[1][2] * base[3][1] -
                base[3][0] * base[1][1] * base[2][2] + base[3][0] * base[1][2] * base[2][1];

    inv[0][1] = -base[0][1] * base[2][2] * base[3][3] + base[0][1] * base[2][3] * base[3][2] +
                base[2][1] * base[0][2] * base[3][3] - base[2][1] * base[0][3] * base[3][2] -
                base[3][1] * base[0][2] * base[2][3] + base[3][1] * base[0][3] * base[2][2];

    inv[1][1] = base[0][0] * base[2][2] * base[3][3] - base[0][0] * base[2][3] * base[3][2] -
                base[2][0] * base[0][2] * base[3][3] + base[2][0] * base[0][3] * base[3][2] +
                base[3][0] * base[0][2] * base[2][3] - base[3][0] * base[0][3] * base[2][2];

    inv[2][1] = -base[0][0] * base[2][1] * base[3][3] + base[0][0] * base[2][3] * base[3][1] +
                base[2][0] * base[0][1] * base[3][3] - base[2][0] * base[0][3] * base[3][1] -
                base[3][0] * base[0][1] * base[2][3] + base[3][0] * base[0][3] * base[2][1];

    inv[3][1] = base[0][0] * base[2][1] * base[3][2] - base[0][0] * base[2][2] * base[3][1] -
                base[2][0] * base[0][1] * base[3][2] + base[2][0] * base[0][2] * base[3][1] +
                base[3][0] * base[0][1] * base[2][2] - base[3][0] * base[0][2] * base[2][1];

    inv[0][2] = base[0][1] * base[1][2] * base[3][3] - base[0][1] * base[1][3] * base[3][2] -
                base[1][1] * base[0][2] * base[3][3] + base[1][1] * base[0][3] * base[3][2] +
                base[3][1] * base[0][2] * base[1][3] - base[3][1] * base[0][3] * base[1][2];

    inv[1][2] = -base[0][0] * base[1][2] * base[3][3] + base[0][0] * base[1][3] * base[3][2] +
                base[1][0] * base[0][2] * base[3][3] - base[1][0] * base[0][3] * base[3][2] -
                base[3][0] * base[0][2] * base[1][3] + base[3][0] * base[0][3] * base[1][2];

    inv[2][2] = base[0][0] * base[1][1] * base[3][3] - base[0][0] * base[1][3] * base[3][1] -
                base[1][0] * base[0][1] * base[3][3] + base[1][0] * base[0][3] * base[3][1] +
                base[3][0] * base[0][1] * base[1][3] - base[3][0] * base[0][3] * base[1][1];

    inv[3][2] = -base[0][0] * base[1][1] * base[3][2] + base[0][0] * base[1][2] * base[3][1] +
                base[1][0] * base[0][1] * base[3][2] - base[1][0] * base[0][2] * base[3][1] -
                base[3][0] * base[0][1] * base[1][2] + base[3][0] * base[0][2] * base[1][1];

    inv[0][3] = -base[0][1] * base[1][2] * base[2][3] + base[0][1] * base[1][3] * base[2][2] +
                base[1][1] * base[0][2] * base[2][3] - base[1][1] * base[0][3] * base[2][2] -
                base[2][1] * base[0][2] * base[1][3] + base[2][1] * base[0][3] * base[1][2];

    inv[1][3] = base[0][0] * base[1][2] * base[2][3] - base[0][0] * base[1][3] * base[2][2] -
                base[1][0] * base[0][2] * base[2][3] + base[1][0] * base[0][3] * base[2][2] +
                base[2][0] * base[0][2] * base[1][3] - base[2][0] * base[0][3] * base[1][2];

    inv[2][3] = -base[0][0] * base[1][1] * base[2][3] + base[0][0] * base[1][3] * base[2][1] +
                base[1][0] * base[0][1] * base[2][3] - base[1][0] * base[0][3] * base[2][1] -
                base[2][0] * base[0][1] * base[1][3] + base[2][0] * base[0][3] * base[1][1];

    inv[3][3] = base[0][0] * base[1][1] * base[2][2] - base[0][0] * base[1][2] * base[2][1] -
                base[1][0] * base[0][1] * base[2][2] + base[1][0] * base[0][2] * base[2][1] +
                base[2][0] * base[0][1] * base[1][2] - base[2][0] * base[0][2] * base[1][1];

    const real det = base[0][0] * inv[0][0] + base[0][1] * inv[1][0] + base[0][2] * inv[2][0] +
                     base[0][3] * inv[3][0];

    if (det == 0.f)
        return false;

    const real invDet = static_cast<real>(1.0) / det;

    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++)
            base[i][j] = inv[i][j] * invDet;

    return true;
}

void Matrix44::transpose() {
    for (u32 i = 0; i < 4; i++)
        for (u32 j = 0; j < 4; j++) {
            const real tmp = base[i][j];
            base[i][j] = base[j][i];
            base[j][i] = tmp;
        }
}

Matrix44 Matrix44::inverseMatrix() const {
    Matrix44 m2((*this));
    m2.inverse();
    return m2;
}

Matrix44 Matrix44::transposeMatrix() const {
    Matrix44 m2((*this));
    m2.transpose();
    return m2;
}

std::ostream& operator<<(std::ostream& os, const Matrix44& m) {

    os << "[ ";
    for (u32 i = 0; i < 3; i++)
        os << m.row(i) << ", ";
    os << m.row(3) << " ]";
    return os;
}

Matrix44 Matrix44::identity() {
    Matrix44 m;
    m.base[0][0] = 1.f;
    m.base[1][1] = 1.f;
    m.base[2][2] = 1.f;
    m.base[3][3] = 1.f;
    return m;
}

} // namespace Kepler3D

#ifdef __GNUC__
#pragma GCC pop_options
#endif
