#include "BHTree.h"

namespace Kepler3D {

namespace BH {

class StrategyPerimeter : public Strategy {
    virtual Decision descendTo(TreeNode& parent, TreeNode& child1, TreeNode& child2,
                               AABB& leafAABB) {
        real perimeter1 = parent.aabb.getPerimeter();

        AABB combinedAABB;
        parent.aabb.encloses(leafAABB, combinedAABB);
        real combinedArea = combinedAABB.getPerimeter();

        // Cost of creating a new parent for this node and the new leaf
        real cost = 2.0f * combinedArea;

        // Minimum cost of pushing the leaf further down the tree
        real inheritanceCost = 2.0f * (combinedArea - perimeter1);

        // Cost of descending into child1
        real cost1;
        if (child1.isLeaf()) {
            AABB aabb;
            child1.aabb.encloses(leafAABB, aabb);
            cost1 = aabb.getPerimeter() + inheritanceCost;
        } else {
            AABB aabb;
            child1.aabb.encloses(leafAABB, aabb);
            real oldArea = m_nodes[child1].aabb.getPerimeter();
            real newArea = aabb.getPerimeter();
            cost1 = (newArea - oldArea) + inheritanceCost;
        }

        // Cost of descending into child2
        real cost2;
        if (child2.isLeaf()) {
            AABB aabb;
            child2.aabb.encloses(leafAABB, aabb);
            cost2 = aabb.getPerimeter() + inheritanceCost;
        } else {
            AABB aabb;
            child2.aabb.encloses(leafAABB, aabb);
            real oldArea = child2.aabb.getPerimeter();
            real newArea = aabb.getPerimeter();
            cost2 = newArea - oldArea + inheritanceCost;
        }

        // Descend according to the minimum cost.
        if (cost < cost1 && cost < cost2)
            return Decision::DontDescend;

        // Descend
        if (cost1 < cost2)
            return Decision::DescendLeft;
        else
            return Decision::DescendRight;
    }
};

} // namespace BH

} // namespace Kepler3D
