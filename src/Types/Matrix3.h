#pragma once

#include "Types/Definitions.h"
#include "Types/Real.h"
#include "Types/Vector3.h"

class Matrix3 {
protected:
  real base[3][3];

public:
  Matrix3(real[3][3] newBase);
  Matrix3(real[3] row1, real[3] row2, real[3] row3);
  Matrix3();
  Vector3 row1() const;
  Vector3 row2() const;
  Vector3 row3() const;
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3 operator+(const Matrix3& v2) const;
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3& operator+=(const Matrix3& v2);
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3 operator-(const Matrix3& v2) const;
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3& operator-=(const Matrix3& v2);
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3 operator*(const Matrix3& v2) const;
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3& operator*=(const Matrix3& v2);
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3 operator*(real s) const;
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3 operator*(int s) const;
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3& operator*=(real s);
  KEPLER_VECCALL KEPLER_HINT_INLINE Matrix3& operator*=(int s);
  Matrix3 inverseMatrix();
  Matrix3 transposeMatrix();
}
