#pragma once

#include "Types/Definitions.h"
#include "Types/Real.h"
#include "Types/Vector3.h"

namespace Kepler3D {

class Matrix44;

class Matrix33 {
    friend class Matrix44;
protected:
    alignas(16) real base[3][3];

public:
    Matrix33();
    Matrix33(real newBase[3][3]);
    Matrix33(real row1[3], real row2[3], real row3[3]);
    Matrix33(Matrix44 m);
    // Matrix33(const Quaternion& rotation);
    // Matrix33(const Quaternion& rotation, const Vector3& scale);
    Matrix33(const Matrix33& m2);
    Matrix33(Matrix33&& x) = default;
    Vector3 row(u32 which) const;
    real& operator[](u32 index);
    KEPLER_VECCALL Matrix33 operator+(const Matrix33& v2) const;
    KEPLER_VECCALL Matrix33& operator+=(const Matrix33& v2);
    KEPLER_VECCALL Matrix33 operator-(const Matrix33& v2) const;
    KEPLER_VECCALL Matrix33& operator-=(const Matrix33& v2);
    KEPLER_VECCALL Matrix33 operator*(const Matrix33& v2) const;
    KEPLER_VECCALL Matrix33& operator*=(const Matrix33& v2);
    KEPLER_VECCALL Matrix33 operator*(real s) const;
    KEPLER_VECCALL Matrix33 operator*(int s) const;
    KEPLER_VECCALL Vector3 operator*(const Vector3& v) const;
    KEPLER_VECCALL Matrix33& operator*=(real s);
    KEPLER_VECCALL Matrix33& operator*=(int s);
    KEPLER_VECCALL Matrix33 clone();
    Matrix33& operator=(const Matrix33& m2) = delete;
    Matrix33& operator=(Matrix33&& a) = default;
    void inverse();
    void transpose();
    Matrix33 inverseMatrix();
    Matrix33 transposeMatrix();

    friend std::ostream& operator<<(std::ostream& os, const Matrix33& v);
};

} // namespace Kepler3D
