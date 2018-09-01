// Based on libCCD's and XenoCollide's implementation.
// libccd: https://github.com/danfis/libccd/blob/master/src/mpr.c
// XenoCollide:
// https://github.com/erwincoumans/xenocollide/blob/master/XenoTestbed/Tests/TestXenoCollide/Collide.cpp
#include <cstring>
#include <memory>
#include "PhysicsEngine/Collision/MPRCollider.h"

namespace Kepler3D {

const real TOLERANCE = 0.00001;
const u32 MAX_ITERATIONS = 100;

typedef struct MinkowskiSet {
    Vector3 base[3];
    void assign(const MinkowskiSet& m) {
        std::memcpy(base, m.base, sizeof(Vector3) * 3);
    }
    void swap(MinkowskiSet& m) {
        MinkowskiSet tmp;
        std::memcpy(tmp.base, m.base, sizeof(Vector3) * 3);
        std::memcpy(m.base, base, sizeof(Vector3) * 3);
        std::memcpy(base, tmp.base, sizeof(Vector3) * 3);
    }
    inline Vector3 diff() const {
        return base[0];
    }
    inline Vector3 left() const {
        return base[2];
    }
    inline Vector3 right() const {
        return base[1];
    }
    Vector3 middlePoint() const {
        return (base[2] + base[1]) * 0.5f;
    }
} MinkowskiSet;

typedef struct Portal {
    alignas(64) MinkowskiSet points[4];
    Vector3 direction() {
        const Vector3 v21 = points[2].diff() - points[1].diff();
        const Vector3 v31 = points[3].diff() - points[1].diff();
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

static PortalInfo FindPortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal);
static bool RefinePortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal);
static void PenetrationTouch(const Portal& portal, real& depth, Vector3& direction,
                             Vector3& position);
static void PenetrationSegment(const Portal& portal, real& depth, Vector3& direction,
                               Vector3& position);
static void PenetrationVoid(real& depth, Vector3& direction, Vector3& position);
static void PenetrationDeep(PhysicalObject& s1, PhysicalObject& s2, Portal& portal, real& depth,
                            Vector3& direction, Vector3& position);

inline void MinkowskiDifference(PhysicalObject& s1, PhysicalObject& s2, const Vector3& ray,
                                MinkowskiSet& set) {
    set.base[1] = s1.support(-ray);
    set.base[2] = s2.support(ray);
    set.base[0] = set.base[2] - set.base[1];
}

bool MPRCollider::collide(PhysicalObject& s1, PhysicalObject& s2) {
    Portal p;
    p.points[0].base[1] = s1.getShapePosition();
    p.points[0].base[2] = s2.getShapePosition();
    p.points[0].base[0] = p.points[0].base[2] - p.points[0].base[1];
    if (p.points[0].base[0] == Vector3(0.0f, 0.0f, 0.0f))
        return true;
    PortalInfo info = FindPortal(s1, s2, p);
    switch (info) {
    case PortalInfo::MissNoColission:
        return false;
    case PortalInfo::NeedsRefinement:
        return RefinePortal(s1, s2, p);
    default:
        return true;
    }
    return false;
}

bool MPRCollider::penetration(PhysicalObject& s1, PhysicalObject& s2, real& penetration,
                              Vector3& position, Vector3& direction) {
    Portal p;
    p.points[0].base[1] = s1.getShapePosition();
    p.points[0].base[2] = s2.getShapePosition();
    p.points[0].base[0] = p.points[0].base[2] - p.points[0].base[1];
    PortalInfo info = FindPortal(s1, s2, p);
    switch (info) {
    case PortalInfo::MissNoColission:
        PenetrationVoid(penetration, direction, position);
        return false;
    case HitOriginLiesInV1:
        PenetrationTouch(p, penetration, direction, position);
        return true;
    case HitOriginLiesInV0V1:
        PenetrationSegment(p, penetration, direction, position);
        return true;
    case PortalInfo::NeedsRefinement:
        if (RefinePortal(s1, s2, p)) {
            PenetrationDeep(s1, s2, p, penetration, direction, position);
            return true;
        } else {
            PenetrationVoid(penetration, direction, position);
            return false;
        }
    default:
        PenetrationVoid(penetration, direction, position);
        return false;
    }
    return false;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
//                      Base Minkowski Portal Refinement Algorithm
///////////////////////////////////////////////////////////////////////////////////////////////////

static PortalInfo IdentifyPortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal,
                                 Vector3 candidate);

static PortalInfo FindPortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal) {
    Vector3 ray = -portal.points[0].diff(); // (0,0,0) - portal.diff()
    ray.normalize();

    // First vertex
    MinkowskiDifference(s1, s2, ray, portal.points[1]);
    real v1Dot = ray.dot(portal.points[1].diff());
    if (v1Dot <= 0.f)
        return PortalInfo::MissNoColission;

    // Second vertex

    ray = portal.points[0].diff().cross(portal.points[1].diff());
    if (Math::IsZero(ray.lengthSquared())) {
        if (portal.points[1].diff() == portal.points[0].diff()) {
            return PortalInfo::HitOriginLiesInV1;
        } else {
            return PortalInfo::HitOriginLiesInV0V1;
        }
    }
    ray.normalize();
    MinkowskiDifference(s1, s2, ray, portal.points[2]);
    real v2Dot = ray.dot(portal.points[2].diff());
    if (v2Dot <= 0.f)
        return PortalInfo::MissNoColission;

    Vector3 v01 = portal.points[1].diff() - portal.points[0].diff();
    Vector3 candidate = v01.cross(portal.points[2].diff() - portal.points[0].diff());
    candidate.normalize();

    if (candidate.dot(portal.points[0].diff()) > 0.f) {
        portal.points[1].swap(portal.points[2]);
        candidate = -candidate;
    }

    return IdentifyPortal(s1, s2, portal, candidate);
}

static PortalInfo IdentifyPortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal,
                                 Vector3 candidate) {
    bool keepLooking = true;
    while (keepLooking) {

        MinkowskiDifference(s1, s2, candidate, portal.points[3]);
        if (candidate.dot(portal.points[3].diff()) <= 0.f)
            return PortalInfo::MissNoColission;

        // check our candidate support crossed with v1 against v0
        Vector3 v13 = portal.points[1].diff().cross(portal.points[3].diff());
        if (v13.dot(portal.points[0].diff()) < 0.f)
            portal.points[2].assign(portal.points[3]);
        else {
            // check our candidate support crossed with v2 against v0
            Vector3 v32 = portal.points[3].diff().cross(portal.points[2].diff());
            if (v32.dot(portal.points[0].diff()) < 0.f)
                portal.points[1].assign(portal.points[3]);
            else
                keepLooking = false;
        }

        if (keepLooking) {
            Vector3 v01 = portal.points[1].diff() - portal.points[0].diff();
            candidate = v01.cross(portal.points[2].diff() - portal.points[0].diff());
            candidate.normalize();
        }
    }
    return PortalInfo::NeedsRefinement;
}

static void ExpandPortal(Portal& portal, MinkowskiSet& candidate) {
    Vector3 v40 = candidate.diff().cross(portal.points[0].diff());
    if (v40.dot(portal.points[1].diff()) > 0.f) {
        if (v40.dot(portal.points[2].diff()) > 0.f)
            portal.points[1].assign(candidate);
        else
            portal.points[3].assign(candidate);
    } else {
        if (v40.dot(portal.points[3].diff()) > 0.f)
            portal.points[2].assign(candidate);
        else
            portal.points[1].assign(candidate);
    }
}

bool PortalReachTolerance(Portal& portal, MinkowskiSet& candidate, Vector3& dir)
{
    real dv1, dv2, dv3, dv4;
    real dot1, dot2, dot3;

    // find the smallest dot product of dir and {v1-v4, v2-v4, v3-v4}

    dv1 = dir.dot(portal.points[1].diff());
    dv2 = dir.dot(portal.points[2].diff());
    dv3 = dir.dot(portal.points[3].diff());
    dv4 = dir.dot(candidate.diff());

    dot1 = dv4 - dv1;
    dot2 = dv4 - dv2;
    dot3 = dv4 - dv3;

    real min = Math::Min(dot1, dot2);
    min = Math::Min(dot1, dot3);

    return min <= TOLERANCE;
}


static bool RefinePortal(PhysicalObject& s1, PhysicalObject& s2, Portal& portal) {
    while (true) {
        Vector3 direction = portal.direction();

        // test if origin is inside the portal
        if (direction.dot(portal.points[1].diff()) >= 0.f) {
            return true;
        }

        MinkowskiSet candidate;
        MinkowskiDifference(s1, s2, direction, candidate);

        // if the new candidate can't expand the portal, call a miss
        if (candidate.diff().dot(direction) < 0.f) {
            return false;
        }

        // check how enclosed is the portal compared to the new candidate and
        // test against tolerance
        if (PortalReachTolerance(portal, candidate, direction)) {
            return false;
        }

        ExpandPortal(portal, candidate);
    }
    return false;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
//                      Penetration Detection
///////////////////////////////////////////////////////////////////////////////////////////////////

real DistanceFromPointToTriangle(Vector3 point, Vector3 t1, Vector3 t2, Vector3 t3,
                                 Vector3& witness);

static void PenetrationTouch(const Portal& portal, real& depth, Vector3& direction,
                             Vector3& position) {
    // Touching contact on portal's v1 - so depth is zero and direction
    // is unimportant and pos can be guessed
    depth = 0.f;
    direction = Vector3(0.f, 0.f, 0.f);
    position = portal.points[1].middlePoint();
}

static void PenetrationSegment(const Portal& portal, real& depth, Vector3& direction,
                               Vector3& position) {
    // Origin lies on v0-v1 segment.
    // Depth is distance to v1, direction also and position must be
    // computed

    position = portal.points[1].middlePoint();
    direction = portal.points[1].diff();
    depth = direction.length();
    direction.normalize();
}

static void PenetrationVoid(real& depth, Vector3& direction, Vector3& position) {
    depth = 0.f;
    position = Vector3(Math::Null(), Math::Null(), Math::Null());
    direction = Vector3(Math::Null(), Math::Null(), Math::Null());
}

static void FindPenetrationPosition(Portal& portal, Vector3& position);

static void PenetrationDeep(PhysicalObject& s1, PhysicalObject& s2, Portal& portal, real& depth,
                            Vector3& direction, Vector3& position) {
    u32 iterations = 0;
    while (iterations < MAX_ITERATIONS) {
        Vector3 direction = portal.direction();

        MinkowskiSet candidate;
        MinkowskiDifference(s1, s2, direction, candidate);

        Vector3 v43 = candidate.diff() - portal.points[3].diff();
        if (v43.dot(direction) <= TOLERANCE)
            break;

        ExpandPortal(portal, candidate);
        iterations++;
    }
    // We refined enough
    depth =
        DistanceFromPointToTriangle(Vector3(0.f, 0.f, 0.f), portal.points[1].diff(),
                                    portal.points[2].diff(), portal.points[3].diff(), direction);
    depth = Math::SquareRoot(depth);
    direction.normalize();
    FindPenetrationPosition(portal, position);
}

static void FindPenetrationPosition(Portal& portal, Vector3& position) {
    real sum = 0.f;
    real b[4];
    Vector3 direction = portal.direction();

    Vector3 v12 = portal.points[1].diff().cross(portal.points[2].diff());
    b[0] = v12.dot(portal.points[3].diff());
    Vector3 v32 = portal.points[3].diff().cross(portal.points[2].diff());
    b[1] = v32.dot(portal.points[0].diff());
    Vector3 v01 = portal.points[0].diff().cross(portal.points[1].diff());
    b[2] = v01.dot(portal.points[3].diff());
    Vector3 v21 = -v12;
    b[3] = v21.dot(portal.points[0].diff());

    sum = b[0] + b[1] + b[2] + b[3];

    if (sum <= 0.f) {
        b[0] = 0.f;
        b[1] = (-v32.dot(direction));
        Vector3 v31 = portal.points[3].diff().cross(portal.points[1].diff());
        b[2] = v31.dot(direction);
        b[3] = v12.dot(direction);
        sum = b[1] + b[2] + b[3];
    }

    real inv = 1.f / sum;

    Vector3 p1(0.f, 0.f, 0.f);
    Vector3 p2(0.f, 0.f, 0.f);
    for (u32 i = 0; i != 4; i++) {
        p1 += portal.points[i].right() * b[i];
        p2 += portal.points[i].left() * b[i];
    }

    position = (p1 + p2) * (0.5f * inv);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
//                      Auxiliary Math Functions
///////////////////////////////////////////////////////////////////////////////////////////////////

real DistancePointToSegment(Vector3 point, Vector3 t1, Vector3 t2, Vector3& witness) {
    real dist, t;
    Vector3 d, a;

    // direction of segment
    d = t2 - t1;
    a = t1 - point;
    t = -a.dot(d) / d.lengthSquared();
    if (t <= 0) {
        dist = (t1 - point).lengthSquared();
        witness = t1;
    } else if (t >= 1.f) {
        dist = (t2 - point).lengthSquared();
        witness = t2;
    } else {
        witness = d * t + t1;
        dist = (witness - point).lengthSquared();
    }

    return dist;
}

real DistanceFromPointToTriangle(Vector3 point, Vector3 t1, Vector3 t2, Vector3 t3,
                                 Vector3& witness) {
    real dist;

    Vector3 d1 = t2 - t1;
    Vector3 d2 = t3 - t1;
    Vector3 a = t1 - point;

    real v = d1.dot(d1);
    real w = d2.dot(d2);

    real p = a.dot(d1);
    real q = a.dot(d2);
    real r = d1.dot(d2);

    real s = (q * r - w * p) / (w * v - r * r);
    real t = (-s * r - q) / w;

    if ((s >= 0.f) && (s <= 1.f) && (t >= 0.f) && (t <= 1.f) && (s + t >= 0.f) && (s + t <= 1.f)) {
        witness = t1 + d1 * s + d2 * t;
        dist = (witness - point).lengthSquared();
    } else {
        dist = DistancePointToSegment(point, t1, t2, witness);
        Vector3 tmp;
        real dist2 = DistancePointToSegment(point, t1, t2, tmp);
        if (dist2 < dist) {
            dist = dist2;
            witness = tmp;
        }

        dist2 = DistancePointToSegment(point, t2, t3, tmp);
        if (dist2 < dist) {
            dist = dist2;
            witness = tmp;
        }
    }

    return dist;
}

} // namespace Kepler3D
