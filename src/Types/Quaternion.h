#pragma once

#include "Types/Real.h"
#include "Types/Vector4.h"

namespace Kepler3D {

class Matrix44;

class Quaternion : public Vector4 {

    friend class Matrix44;

public:
    Quaternion();
    Quaternion(real x, real y, real z, real w);
    Quaternion(real cons[4]);
    Quaternion(Vector3 v2, real w);
    Quaternion(Vector4 v2);
    Quaternion(const Quaternion& x) = default;
    Quaternion(Quaternion&& x) = default;
    ~Quaternion() = default;
    KEPLER_VECCALL Quaternion operator*(const Quaternion& v2) const;
    KEPLER_VECCALL Quaternion operator*(real s) const;
    KEPLER_VECCALL Quaternion& operator*=(const Quaternion& v2);
    Quaternion& operator=(const Quaternion& a) = default;
    Quaternion& operator=(Quaternion&& a) = default;
    KEPLER_VECCALL Quaternion conjugate() const;
    KEPLER_VECCALL Quaternion reciprocal() const;
    KEPLER_VECCALL Vector3 rotate(const Vector3& v) const;
    KEPLER_VECCALL void addScaledVector(const Vector3& vector, real scale);

    static Quaternion fromEulerAngles(real pitch, real roll, real yaw);
};

} // namespace Kepler3D
