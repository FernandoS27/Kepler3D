#pragma once

#include "Types/Types.h"

namespace Kepler3D {

class AABB {
public:
    AABB() = default;
    ~AABB() = default;

    AABB(const AABB& a) = default;
    AABB(AABB&& a) = default;

    inline void enclose(const AABB& b) {
        minBounds = minBounds.min(b.minBounds);
        maxBounds = maxBounds.max(b.maxBounds);
    }

    inline void combine(const AABB& a, const AABB& b) {
        minBounds = a.minBounds.min(b.minBounds);
        maxBounds = a.maxBounds.max(b.maxBounds);
    }

    inline void encloses(const AABB& b, AABB& savy) const {
        savy.minBounds = minBounds.min(b.minBounds);
        savy.maxBounds = maxBounds.max(b.maxBounds);
    }

    bool intersects(const AABB& b) const {
        Vector3 v1 = b.minBounds - maxBounds;
        Vector3 v2 = minBounds - b.maxBounds;
        if (v1.x() > 0.0f || v2.x() > 0.0f)
            return false;
        if (v1.y() > 0.0f || v2.y() > 0.0f)
            return false;
        if (v1.z() > 0.0f || v2.z() > 0.0f)
            return false;
        return true;
    }

    real getPerimeter() {
        Vector3 v1 = maxBounds - minBounds;
        Vector3 v2(2.f, 2.f, 2.f);
        return v1.dot(v2);
    }

    inline Vector3 getMinBounds() const {
        return minBounds;
    }

    inline Vector3 getMaxBounds() const {
        return maxBounds;
    }

    inline void setMinBounds(const Vector3& min) {
        minBounds = min;
    }

    inline void setMaxBounds(const Vector3& max) {
        maxBounds = max;
    }

protected:
    Vector3 minBounds;
    Vector3 maxBounds;
};

} // namespace Kepler3D
