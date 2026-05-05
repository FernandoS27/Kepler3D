
#include <cstring>
#include <utility>
#include "Types/Matrix33.h"
#include "Types/Matrix44.h"

#ifdef __GNUC__
#pragma GCC push_options
#pragma GCC optimize("-ftree-vectorize")
#endif

namespace Kepler3D {

Matrix33::Matrix33() {
    const real zero[9] = {}; // zero initialization.
    std::memcpy(base, zero, sizeof(real) * 3 * 3);
}

Matrix33::Matrix33(real newBase[3][3]) {
    std::memcpy(base, newBase, sizeof(real) * 3 * 3);
}

Matrix33::Matrix33(real row1[3], real row2[3], real row3[3]) {
    std::memcpy(base[0], row1, sizeof(real) * 3);
    std::memcpy(base[1], row2, sizeof(real) * 3);
    std::memcpy(base[2], row3, sizeof(real) * 3);
}

Matrix33::Matrix33(const Matrix33& m2) {
    std::memcpy(base, m2.base, sizeof(real) * 3 * 3);
}

Matrix33::Matrix33(Matrix44 m) {
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 3; j++) {
            base[i][j] = m.base[i][j];
        }
    }
}

Vector3 Matrix33::row(u32 which) const {
    return Vector3(base[which][0], base[which][1], base[which][2]);
}

real& Matrix33::operator[](u32 index) {
    return base[index / 3][index % 3];
}

KEPLER_VECCALL Matrix33 Matrix33::operator+(const Matrix33& v2) const {
    Matrix33 m;
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++) {
            m.base[i][j] = base[i][j] + v2.base[i][j];
        }
    return m;
}

KEPLER_VECCALL Matrix33& Matrix33::operator+=(const Matrix33& v2) {
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++) {
            this->base[i][j] = this->base[i][j] + v2.base[i][j];
        }
    return (*this);
}

KEPLER_VECCALL Matrix33 Matrix33::operator-(const Matrix33& v2) const {
    Matrix33 m;
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++) {
            m.base[i][j] = base[i][j] - v2.base[i][j];
        }
    return m;
}

KEPLER_VECCALL Matrix33& Matrix33::operator-=(const Matrix33& v2) {
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++) {
            this->base[i][j] = this->base[i][j] - v2.base[i][j];
        }
    return (*this);
}

KEPLER_VECCALL Matrix33 Matrix33::operator*(const Matrix33& v2) const {
    Matrix33 m;
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++)
            for (u32 k = 0; k < 3; k++) {
                m.base[i][j] += base[i][k] * v2.base[k][j];
            }
    return m;
}

KEPLER_VECCALL Matrix33& Matrix33::operator*=(const Matrix33& v2) {
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++)
            for (u32 k = 0; k < 3; k++) {
                this->base[i][j] = base[i][k] * v2.base[k][j];
            }
    return (*this);
}

KEPLER_VECCALL Matrix33 Matrix33::operator*(real s) const {
    Matrix33 m;
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++) {
            m.base[i][j] = base[i][j] * s;
        }
    return m;
}

KEPLER_VECCALL Matrix33 Matrix33::operator*(int s) const {
    Matrix33 m;
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++) {
            m.base[i][j] = base[i][j] * (real)s;
        }
    return m;
}

KEPLER_VECCALL Vector3 Matrix33::operator*(const Vector3& v) const {
    Vector3 v2;
    Vector3 v3 = v;
    for (u32 i = 0; i < 3; i++) {
        real sum = 0.f;
        for (u32 j = 0; j < 3; j++) {
            sum += base[i][j] * v3[j];
        }
        v2[i] = sum;
    }
    return v2;
}

KEPLER_VECCALL Matrix33& Matrix33::operator*=(real s) {
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++) {
            this->base[i][j] = this->base[i][j] * s;
        }
    return (*this);
}

KEPLER_VECCALL Matrix33& Matrix33::operator*=(int s) {
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++) {
            this->base[i][j] = this->base[i][j] * (real)s;
        }
    return (*this);
}

KEPLER_VECCALL Matrix33 Matrix33::clone() {
    Matrix33 m;
    std::memcpy(m.base, base, sizeof(real) * 3 * 3);
    return m;
}

void Matrix33::inverse() {
    real tmp[3][3];
    std::memcpy(tmp, base, sizeof(real) * 3 * 3);
    const real determinant = tmp[0][0] * (tmp[1][1] * tmp[2][2] - tmp[2][1] * tmp[1][2]) -
                             tmp[0][1] * (tmp[1][0] * tmp[2][2] - tmp[1][2] * tmp[2][0]) +
                             tmp[0][2] * (tmp[1][0] * tmp[2][1] - tmp[1][1] * tmp[2][0]);
    const real invdet = 1 / determinant;
    base[0][0] = (tmp[1][1] * tmp[2][2] - tmp[2][1] * tmp[1][2]) * invdet;
    base[1][0] = -(tmp[0][1] * tmp[2][2] - tmp[0][2] * tmp[2][1]) * invdet;
    base[2][0] = (tmp[0][1] * tmp[1][2] - tmp[0][2] * tmp[1][1]) * invdet;
    base[0][1] = -(tmp[1][0] * tmp[2][2] - tmp[1][2] * tmp[2][0]) * invdet;
    base[1][1] = (tmp[0][0] * tmp[2][2] - tmp[0][2] * tmp[2][0]) * invdet;
    base[2][1] = -(tmp[0][0] * tmp[1][2] - tmp[1][0] * tmp[0][2]) * invdet;
    base[0][2] = (tmp[1][0] * tmp[2][1] - tmp[2][0] * tmp[1][1]) * invdet;
    base[1][2] = -(tmp[0][0] * tmp[2][1] - tmp[2][0] * tmp[0][1]) * invdet;
    base[2][2] = (tmp[0][0] * tmp[1][1] - tmp[1][0] * tmp[0][1]) * invdet;
}

Matrix33 Matrix33::inverseMatrix() {
    Matrix33 m = clone();
    m.inverse();
    return m;
}

void Matrix33::transpose() {
    for (u32 i = 0; i < 3; i++)
        for (u32 j = 0; j < 3; j++) {
            const real tmp = base[i][j];
            base[i][j] = base[j][i];
            base[j][i] = tmp;
        }
}

Matrix33 Matrix33::transposeMatrix() {
    Matrix33 m = clone();
    m.transpose();
    return m;
}

std::ostream& operator<<(std::ostream& os, const Matrix33& m) {

    os << "[ ";
    for (u32 i = 0; i < 2; i++)
        os << m.row(i) << ", ";
    os << m.row(2) << " ]";
    return os;
}

} // namespace Kepler3D

#ifdef __GNUC__
#pragma GCC pop_options
#endif
