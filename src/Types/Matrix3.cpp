
Matrix3 Matrix3::inverseMatrix() {
    Matrix3 m;
    double determinant = +base[0][0] * (base[1][1] * base[2][2] - base[2][1] * base[1][2]) -
                         base[0][1] * (base[1][0] * base[2][2] - base[1][2] * base[2][0]) +
                         base[0][2] * (base[1][0] * base[2][1] - base[1][1] * base[2][0]);
    double invdet = 1 / determinant;
    m.base[0][0] = (base[1][1] * base[2][2] - base[2][1] * base[1][2]) * invdet;
    m.base[1][0] = -(base[0][1] * base[2][2] - base[0][2] * base[2][1]) * invdet;
    m.base[2][0] = (base[0][1] * base[1][2] - base[0][2] * base[1][1]) * invdet;
    m.base[0][1] = -(base[1][0] * base[2][2] - base[1][2] * base[2][0]) * invdet;
    m.base[1][1] = (base[0][0] * base[2][2] - base[0][2] * base[2][0]) * invdet;
    m.base[2][1] = -(base[0][0] * base[1][2] - base[1][0] * base[0][2]) * invdet;
    m.base[0][2] = (base[1][0] * base[2][1] - base[2][0] * base[1][1]) * invdet;
    m.base[1][2] = -(base[0][0] * base[2][1] - base[2][0] * base[0][1]) * invdet;
    m.base[2][2] = (base[0][0] * base[1][1] - base[1][0] * base[0][1]) * invdet;
    return m;
}
