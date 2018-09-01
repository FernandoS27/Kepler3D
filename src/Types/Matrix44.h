#pragma once

#include <iostream>
#include "Types/Definitions.h"
#include "Types/Quaternion.h"
#include "Types/Real.h"
#include "Types/Vector3.h"
#include "Types/Vector4.h"

class Matrix33;

namespace Kepler3D {

class Matrix44 {

    friend class Matrix33;

protected:
    alignas(16) real base[4][4];

public:
    Matrix44();
    ~Matrix44() = default;
    Matrix44(real newBase[4][4]);
    Matrix44(real row1[4], real row2[4], real row3[4], real row4[4]);
    Matrix44(const Vector3& position, const Quaternion& rotation);
    Matrix44(const Vector3& position, const Quaternion& rotation, const Vector3& scale);
    Matrix44(const Matrix44& m2);
    Matrix44(Matrix44&& x) = default;
    KEPLER_VECCALL void access(const real** p) const;
    KEPLER_VECCALL Vector4 row(u32 which) const;
    KEPLER_VECCALL void assignRow(u32 which, const Vector4& v);
    KEPLER_VECCALL void assignRow(u32 which, const real row[4]);
    KEPLER_VECCALL Matrix44 operator+(const Matrix44& v2) const;
    KEPLER_VECCALL Matrix44& operator+=(const Matrix44& v2);
    KEPLER_VECCALL Matrix44 operator-(const Matrix44& v2) const;
    KEPLER_VECCALL Matrix44& operator-=(const Matrix44& v2);
    KEPLER_VECCALL Matrix44 operator*(const Matrix44& v2) const;
    KEPLER_VECCALL Matrix44& operator*=(const Matrix44& v2);
    KEPLER_VECCALL Matrix44 operator*(real s) const;
    KEPLER_VECCALL Matrix44 operator*(int s) const;
    KEPLER_VECCALL Vector4 operator*(const Vector4& v) const;
    KEPLER_VECCALL Vector3 operator*(const Vector3& v) const;
    KEPLER_VECCALL Matrix44& operator*=(real s);
    KEPLER_VECCALL Matrix44& operator*=(int s);
    KEPLER_VECCALL bool similar(const Matrix44& m2);
    KEPLER_VECCALL Matrix44 clone();
    KEPLER_VECCALL void transform(const Vector3& position, const Quaternion& rotation);
    KEPLER_VECCALL void transform(const Vector3& position, const Quaternion& rotation,
                                  const Vector3& scale);
    KEPLER_VECCALL void decomposeTransform(Vector3& position, Quaternion& rotation, Vector3& scale);
    Matrix44& operator=(const Matrix44& m2) = delete;
    Matrix44& operator=(Matrix44&& a) = default;
    bool inverse();
    void transpose();
    Matrix44 inverseMatrix() const;
    Matrix44 transposeMatrix() const;
    friend std::ostream& operator<<(std::ostream& os, const Matrix44& v);

    static Matrix44 identity();
};

} // namespace Kepler3D
