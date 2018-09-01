#pragma once

#include <unordered_map>
#include <utility>
#include "Common/MemoryPool.h"
#include "PhysicsEngine/Shapes/Box.h"
#include "PhysicsEngine/Shapes/Capsule.h"
#include "PhysicsEngine/Shapes/ConvexHull.h"
#include "PhysicsEngine/Shapes/Cylinder.h"
#include "PhysicsEngine/Shapes/Shape.h"
#include "PhysicsEngine/Shapes/Sphere.h"
#include "Types/Types.h"

namespace Kepler3D {

class ShapesManager {

public:
    ShapesManager() : boxes(), spheres(), cylinders(), capsules(), convexHulls() {
        shapesIndex = 0;
        shapesCount = 0;
    };
    ~ShapesManager() = default;

    u32 insertBox(real width, real length, real height, Transform& transform) {
        ShapeBlob b;
        b.innerIndex = boxes.emplace(transform.position, transform.rotation, transform.scale, width,
                                     length, height);
        b.reference = &boxes[b.innerIndex];
        u32 newIndex = shapesIndex;
        shapeMapper[newIndex] = b;
        shapesIndex++;
        shapesCount++;
        return newIndex;
    }

    u32 insertSphere(real radius, Transform& transform) {
        ShapeBlob b;
        b.innerIndex =
            spheres.emplace(transform.position, transform.rotation, transform.scale, radius);
        b.reference = &spheres[b.innerIndex];
        u32 newIndex = shapesIndex;
        shapeMapper[newIndex] = b;
        shapesIndex++;
        shapesCount++;
        return newIndex;
    }

    u32 insertCapsule(real radius, real length, Transform& transform) {
        ShapeBlob b;
        b.innerIndex = capsules.emplace(transform.position, transform.rotation, transform.scale,
                                        radius, length);
        b.reference = &capsules[b.innerIndex];
        u32 newIndex = shapesIndex;
        shapeMapper[newIndex] = b;
        shapesIndex++;
        shapesCount++;
        return newIndex;
    }

    u32 insertCylinder(real radius, real length, Transform& transform) {
        ShapeBlob b;
        b.innerIndex = cylinders.emplace(transform.position, transform.rotation, transform.scale,
                                         radius, length);
        b.reference = &cylinders[b.innerIndex];
        u32 newIndex = shapesIndex;
        shapeMapper[newIndex] = b;
        shapesIndex++;
        shapesCount++;
        return newIndex;
    }

    Shape* getShape(u32 index) {
        return shapeMapper[index].reference;
    }

    u32 getNumberShapes() {
        return shapesCount;
    }

    // Members
private:
    struct ShapeBlob {
        u32 innerIndex;
        Shape* reference;
    };

    u32 shapesIndex;
    u32 shapesCount;
    MemoryPool<Shapes::Box, 128> boxes;
    MemoryPool<Shapes::Sphere, 128> spheres;
    MemoryPool<Shapes::Cylinder, 128> cylinders;
    MemoryPool<Shapes::Capsule, 128> capsules;
    MemoryPool<Shapes::ConvexHull, 32> convexHulls;
    std::unordered_map<u32, ShapeBlob> shapeMapper;
};

} // namespace Kepler3D
