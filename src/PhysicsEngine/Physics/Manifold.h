#pragma once

#include "Types/Types.h"

namespace Kepler3D {

typedef struct Contact {
    Vector3 position;
    Vector3 normal;
    real penetration;
} Contact;

typedef struct Manifold {
    PhysicalObject* objA;
    PhysicalObject* objB;
    std::vector<Contact> contactPoints;
    void insertContact(const Contact& c) {
        contactPoints.push_back(c);
    }
} Manifold;

} // namespace Kepler3D
