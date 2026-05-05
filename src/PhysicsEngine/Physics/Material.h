#pragma once

#include "Types/Types.h"

namespace Kepler3D {

class Material {
private:
    real density;
    real friction;
    real restitution;
    real damping;

public:
    Material(real densityI, real frictionI, real restitutionI, real dampingI) {
        density = densityI;
        friction = frictionI;
        restitution = restitutionI;
        damping = dampingI;
    }

    inline real getDensity() {
        return density;
    }

    inline real getFriction() {
        return friction;
    }

    inline real getRestitution() {
        return restitution;
    }

    inline real getDamping() {
        return damping;
    }

    void setDensity(real value) {
        density = value;
    }

    void setFriction(real value) {
        friction = value;
    }

    void setRestitution(real value) {
        restitution = value;
    }

    void setDamping(real value) {
        damping = value;
    }
};

} // namespace Kepler3D
