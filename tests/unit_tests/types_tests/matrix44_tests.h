
#include <Types/Vector3.h>
#include <Types/Vector4.h>
#include <Types/Quaternion.h>
#include <Types/Matrix44.h>
#include <iostream>
#include <random>

TEST_CASE("Multiplication Properties", "[Matrix44]") {
    std::random_device rd;  //Will be used to obtain a seed for the random number engine
    std::mt19937 gen(rd()); //Standard mersenne_twister_engine seeded with rd()
    std::uniform_real_distribution<> dis(-5.0, 5.0);
    Kepler3D::Matrix44 m = Kepler3D::Matrix44::identity();
    Kepler3D::Vector4 v(dis(gen), dis(gen), dis(gen), dis(gen));
    Kepler3D::Vector4 v2 = m * v;

    REQUIRE( v2.similar(v) );
}

TEST_CASE("Transform Properties", "[Matrix44]") {
    Kepler3D::Vector3 pos(0.f, 0.f, 0.f);
    Kepler3D::Quaternion rot(0.f, 0.f, 0.f, 1.0f);
    Kepler3D::Vector3 scale(1.f, 1.f, 1.f);
    Kepler3D::Matrix44 trans(pos, rot, scale);

    REQUIRE( trans.similar(Kepler3D::Matrix44::identity()) );

    std::random_device rd;  //Will be used to obtain a seed for the random number engine
    std::mt19937 gen(rd()); //Standard mersenne_twister_engine seeded with rd()
    std::uniform_real_distribution<> pidis(-3.1415, 3.1415);
    std::uniform_real_distribution<> tdis(-1000.0, 1000.0);
    std::uniform_real_distribution<> sdis(0.001, 2.0);

    pos = Kepler3D::Vector3(tdis(gen), tdis(gen), tdis(gen));
    rot = Kepler3D::Quaternion::fromEulerAngles(pidis(gen),pidis(gen),pidis(gen));
    scale = Kepler3D::Vector3(sdis(gen), sdis(gen), sdis(gen));
    trans.transform(pos, rot, scale);
    Kepler3D::Matrix44 invTrans = trans.inverseMatrix();

    Kepler3D::Vector3 test(tdis(gen), tdis(gen), tdis(gen));
    Kepler3D::Vector3 test2 = invTrans * (trans * test);

    REQUIRE( test2.similar(test) );
}
