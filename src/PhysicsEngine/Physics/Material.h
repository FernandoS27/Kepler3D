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

    void setDensity(real density) {
        this->density = density;
    }

    void setFriction(real friction) {
        this->friction = friction;
    }

    void setRestitution(real restitution) {
        this->restitution = restitution;
    }

    void setDamping(real damping) {
        this->damping = damping;
    }
};

} // namespace Kepler3D
