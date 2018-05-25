
#include <Types/Vector3.h>
#include <Types/Vector4.h>
#include <iostream>
#include <random>

Kepler3D::Vector3 randomVector(std::mt19937& gen) {
    static std::uniform_real_distribution<> dis(-1000000.0f, 1000000.0f);
    return Kepler3D::Vector3(dis(gen), dis(gen), dis(gen));
}

TEST_CASE("Vector Algebraic Properties", "[Vector3]") {
    std::random_device rd;  //Will be used to obtain a seed for the random number engine
    std::mt19937 gen(rd()); //Standard mersenne_twister_engine seeded with rd()
}

TEST_CASE("Vector Dot Product Properties", "[Vector3]") {
    std::random_device rd;  //Will be used to obtain a seed for the random number engine
    std::mt19937 gen(rd()); //Standard mersenne_twister_engine seeded with rd()
    std::uniform_real_distribution<> dis(-5.f, 5.f);

    auto v1 = randomVector(gen);
    auto v2 = randomVector(gen);
    auto v3 = randomVector(gen);
    Kepler3D::real c1 = dis(gen);

    REQUIRE( Kepler3D::Math::AreSimilar(v1.dot(v1), v1.lengthSquared()) );
    REQUIRE( Kepler3D::Math::AreSimilar(v1.dot(v2), v2.dot(v1)) );
    REQUIRE( Kepler3D::Math::AreSimilar(v1.dot(v2 + v3), v1.dot(v2) + v1.dot(v3)) );
    REQUIRE( Kepler3D::Math::AreSimilar(v1.dot(v2 * c1), v1.dot(v2) * c1) );
}

TEST_CASE("Vector Cross Product Properties", "[Vector3]") {
    std::random_device rd;  //Will be used to obtain a seed for the random number engine
    std::mt19937 gen(rd()); //Standard mersenne_twister_engine seeded with rd()
    std::uniform_real_distribution<> dis(-5.f, 5.f);

    auto v1 = randomVector(gen);
    auto v2 = randomVector(gen);
    auto v3 = randomVector(gen);
    Kepler3D::real c1 = dis(gen);

    REQUIRE( v1.cross(v2).similar(-v2.cross(v1)) );
    REQUIRE(Kepler3D::Math::AreSimilar(v1.dot(v2.cross(v3)), v3.dot(v1.cross(v2)) ));
    REQUIRE( v1.cross(v2.cross(v3)).similar(v2 * v3.dot(v1) - v3 * v1.dot(v2) ) );
    REQUIRE( v1.cross(v2 + v3).similar(v1.cross(v2) + v1.cross(v3)) );

}
