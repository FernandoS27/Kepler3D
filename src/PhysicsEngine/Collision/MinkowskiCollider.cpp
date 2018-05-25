// Based on libCCD's and XenoCollide's implementation.
// libccd: https://github.com/danfis/libccd/blob/master/src/mpr.c
// XenoCollide: https://github.com/erwincoumans/xenocollide/blob/master/XenoTestbed/Tests/TestXenoCollide/Collide.cpp

#include "PhysicsEngine/Collision/MinkowskiCollider.h"

namespace Kepler3D {

const real TOLERANCE = 0.00001;

typedef struct alignas(64) Portal {
    Vector3 points[4];
    Vector3 direction() {
        const Vector3 v21 = points[2] - points[1];
        const Vector3 v31 = points[3] - points[1];
        Vector3 dir = v21.cross(v31);
        dir.normalize();
        return dir;
    }
} Portal;

enum PortalInfo : s32 {
    MissNoColission = 0,
    NeedsRefinement = 1,
    HitOriginLiesInV1 = 2,
    HitOriginLiesInV0V1 = 3
};

PortalInfo findCandidatePortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal);
bool refinePortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal);

inline Vector3 MinkowskiDifference(PhysicalObject& s1, PhysicalObject& s2, const Vector3& ray) {
    return s2.support(ray) - s1.support(-ray);
}

bool MinkowskiCollider::collide(PhysicalObject& s1, PhysicalObject& s2) {
    Portal p;
    p.points[0] = s2.shape->getPosition() - s1.shape->getPosition();
    if (p.points[0] == Vector3(0.0f, 0.0f, 0.0f))
        return true;
    PortalInfo info = findCandidatePortal(s1, s2, p);
    switch (info) {
        case PortalInfo::MissNoColission:
            return false;
        case PortalInfo::NeedsRefinement:
            return refinePortal(s1, s2, p);
        default:
            return true;
    }
    return false;
}

bool MinkowskiCollider::penetration(PhysicalObject& s1, PhysicalObject& s2, real& penetration, Vector3& position, Vector3& direction) {
    Portal p;
    p.points[0] = s2.shape->getPosition() - s1.shape->getPosition();
    PortalInfo info = findCandidatePortal(s1, s2, p);
    penetration = 0.f;
    position = p.points[0];
    direction = p.direction();
    switch (info) {
        case PortalInfo::MissNoColission:
            return false;
        case PortalInfo::NeedsRefinement:
            return refinePortal(s1, s2, p);
        default:
            return true;
    }
    return false;
}

PortalInfo identifyPortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal, Vector3 candidate);

PortalInfo findCandidatePortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal) {
    Vector3 ray = - portal.points[0]; // (0,0,0) - portal.points[0]
    ray.normalize();

    // First vertex
    portal.points[1] = MinkowskiDifference(s1, s2, ray);
    real v1Dot = ray.dot(portal.points[1]);
    if (v1Dot <= 0.f)
        return PortalInfo::MissNoColission;

    // Second vertex

    ray = portal.points[0].cross(portal.points[1]);
    if (Math::IsZero(ray.lengthSquared())) {
        if (portal.points[1] == portal.points[0]) {
            return PortalInfo::HitOriginLiesInV1;
        }
        else {
            return PortalInfo::HitOriginLiesInV0V1;
        }
    }
    ray.normalize();
    portal.points[2] = MinkowskiDifference(s1, s2, ray);
    real v2Dot = ray.dot(portal.points[2]);
    if (v2Dot <= 0.f)
        return PortalInfo::MissNoColission;

    Vector3 v01 = portal.points[1] - portal.points[0];
    Vector3 candidate = v01.cross(portal.points[2] - portal.points[0]);
    candidate.normalize();

    if (candidate.dot(portal.points[0]) > 0.f) {
        portal.points[1].swap(portal.points[2]);
        candidate = -candidate;
    }

    return identifyPortal(s1, s2, portal, candidate);
}

PortalInfo identifyPortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal, Vector3 candidate) {
    bool keepLooking = true;
    while (keepLooking) {

        portal.points[3] = MinkowskiDifference(s1, s2, candidate);
        if (candidate.dot(portal.points[3]) <= 0.f)
            return PortalInfo::MissNoColission;

        // check our candidate support crossed with v1 against v0
        Vector3 v13 = portal.points[1].cross(portal.points[3]);
        if (v13.dot(portal.points[0]) < 0.f)
            portal.points[2] = portal.points[3];
        else {
            // check our candidate support crossed with v2 against v0
            Vector3 v32 = portal.points[3].cross(portal.points[2]);
            if (v32.dot(portal.points[0]) < 0.f)
                portal.points[1] = portal.points[3];
            else keepLooking = false;
        }

        if (keepLooking) {
            Vector3 v01 = portal.points[1] - portal.points[0];
            candidate = v01.cross(portal.points[2] - portal.points[0]);
            candidate.normalize();
        }
    }
    return PortalInfo::NeedsRefinement;
}

bool refinePortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal) {
    u32 iters = 0;
    while (true) {
        Vector3 direction = portal.direction();

        // test if origin is inside the portal
        if (direction.dot(portal.points[1]) >= 0.f) {
            return true;
        }

        Vector3 candidate = MinkowskiDifference(s1, s2, direction);

        // if the new candidate can't expand the portal, call a miss
        if (candidate.dot(direction) <= 0.f) {
            return false;
        }

        // check how enclosed is the portal compared to the new candidate and
        // test against tolerance
        Vector3 v43 = candidate - portal.points[3];
        if (v43.dot(direction) <= TOLERANCE) {
            return false;
        }

        if (iters > 100)
            return false;
        iters++;

        Vector3 newPoint = candidate.cross(portal.points[0]);
        if (newPoint.dot(portal.points[1]) > 0.f) {
            if (newPoint.dot(portal.points[2]) > 0.f)
                portal.points[1] = newPoint;
            else
                portal.points[3] = newPoint;
        }
        else {
            if (newPoint.dot(portal.points[3]) > 0.f)
                portal.points[2] = newPoint;
            else
                portal.points[1] = newPoint;
        }
    }
    return false;
}

} // Kepler3D
