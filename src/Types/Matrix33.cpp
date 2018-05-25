
namespace Kepler3D {

void Matrix33::inverse() {
    const real tmp[3][3];
    std::memcpy(tmp, base, sizeof(real)*3*3);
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

} // Kepler3D
