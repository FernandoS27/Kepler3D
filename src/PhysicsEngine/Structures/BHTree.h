
#pragma once

#include <vector>
#include <string.h>
#include "Types/Types.h"
#include "Common/MemoryPool.h"
#include <cassert>

namespace Kepler3D {

namespace BH {

constexpr s32 InitialNodeCapacity = 32;
constexpr real aabbExtension = 0.001f;
constexpr real aabbMultiplier = 0.01f;
constexpr s32 nullNode = -1;

template <typename U>
struct TreeNode {
    inline bool isLeaf() const {
        return child1 == nullNode;
    }

    /// Enlarged AABB
    AABB aabb;
    union {
        s32 parent;
        s32 next;
    };

    s32 child1;
    s32 child2;

    // leaf = 0, free node = -1
    s32 height;

    U userData;
};

enum Decision { DontDescend, DescendLeft, DescendRight };

template <typename U>
class Strategy {
    virtual Decision descendTo(TreeNode<U>& parent, TreeNode<U>& child1, TreeNode<U>& child2,
                               AABB& leafAABB);
};

} // namespace BH

/*
 *   Bounding Hierarchy Tree
 *     Heavily based on Box2D's DynamicTree by Erin Catto:
 *     https://github.com/erincatto/Box2D/blob/master/Box2D/Box2D/Collision/b2DynamicTree.h
 */
template <typename U>
class BHTree {
public:
    BHTree();
    ~BHTree() = default;

    s32 createProxy(const AABB& bounding, U userData);
    void destroyProxy(s32 proxyId);
    bool moveProxy(s32 proxyId, const AABB& bounding, const Vector3& displacement);

    inline U getUserData(s32 proxyId) {
        return m_nodes[proxyId].userData;
    }

    inline const AABB& getFatAABB(s32 proxyId) {
        return m_nodes[proxyId].aabb;
    }

    template <typename T>
    void query(T* callback, const AABB& aabb) {
        std::vector<s32> stack(256);
        stack.push_back(m_root);
        while (stack.size() > 0) {
            s32 nodeId = stack.back();
            stack.pop_back();
            if (nodeId == BH::nullNode)
                continue;

            const BH::TreeNode<U>* node = &m_nodes[nodeId];

            if (node->aabb.intersects(aabb)) {
                if (node->isLeaf()) {
                    bool proceed = callback->queryCallback(nodeId);
                    if (!proceed)
                        return;
                } else {
                    stack.push_back(node->child1);
                    stack.push_back(node->child2);
                }
            }
        }
    }
    // template <typename T>
    // void rayCast(T* callback, const rayCastInput& input) const;

    s32 getHeight();
    s32 getMaxBalance() const;
    real getAreaRatio() const;
    void rebuildBottomUp();

    void shiftOrigin(const Vector3& newOrigin);

    void clear();

private:
    void init();
    s32 allocateNode();

    void freeNode(s32 node);

    void insertLeaf(s32 node);
    void removeLeaf(s32 node);

    s32 balance(s32 index);

    s32 computeHeight() const;
    s32 computeHeight(s32 nodeId) const;

    s32 m_root;
    MemoryPool<BH::TreeNode<U>, 256> m_nodes;
    u32 m_nodeCount;
    /// This is used to incrementally traverse the tree for re-balancing.
    u32 m_path;
    u32 m_insertionCount;
};

template <typename U>
void BHTree<U>::init() {
    m_root = BH::nullNode;
    m_nodeCount = 0;
    m_nodes.clear();
    //m_nodes.reserve(256);
    m_path = 0;
    m_insertionCount = 0;
}

template <typename U>
BHTree<U>::BHTree() : m_nodes() {
    init();
}

template <typename U>
void BHTree<U>::clear() {
    init();
}

// Allocate a node from the pool. Grow the pool if necessary.
template <typename U>
s32 BHTree<U>::allocateNode() {
    s32 nodeId;
    nodeId = m_nodes.emplace();
    m_nodes[nodeId].parent = BH::nullNode;
    m_nodes[nodeId].child1 = BH::nullNode;
    m_nodes[nodeId].child2 = BH::nullNode;
    m_nodes[nodeId].height = 0;
    ++m_nodeCount;

    return nodeId;
}

template <typename U>
void BHTree<U>::freeNode(s32 nodeId) {
    m_nodes.erase(nodeId);
    --m_nodeCount;
}

// Create a proxy in the tree as a leaf node. We return the index
// of the node instead of a pointer so that we can grow
// the node pool.
template <typename U>
s32 BHTree<U>::createProxy(const AABB& aabb, U userData) {
    s32 proxyId = allocateNode();

    // Fatten the aabb.
    Vector3 r(BH::aabbExtension, BH::aabbExtension, BH::aabbExtension);
    m_nodes[proxyId].aabb.setMinBounds(aabb.getMinBounds() - r);
    m_nodes[proxyId].aabb.setMaxBounds(aabb.getMaxBounds() + r);
    m_nodes[proxyId].userData = userData;
    m_nodes[proxyId].height = 0;

    insertLeaf(proxyId);

    return proxyId;
}

template <typename U>
void BHTree<U>::destroyProxy(s32 proxyId) {
    removeLeaf(proxyId);
    freeNode(proxyId);
}

template <typename U>
bool BHTree<U>::moveProxy(s32 proxyId, const AABB& aabb, const Vector3& displacement) {
    if (m_nodes[proxyId].aabb.contains(aabb))
        return false;

    removeLeaf(proxyId);

    // Extend AABB.
    AABB b = aabb;
    Vector3 r(BH::aabbExtension, BH::aabbExtension, BH::aabbExtension);

    Vector3 min = b.getMinBounds() - r;
    Vector3 max = b.getMaxBounds() + r;

    // Predict AABB displacement.
    Vector3 d = displacement * BH::aabbMultiplier;

    if (d.x() < 0.0f)
        min.setIndex(0, min.x() + d.x());
    else
        max.setIndex(0, max.x() + d.x());

    if (d.y() < 0.0f)
        min.setIndex(0, min.y() + d.y());
    else
        max.setIndex(0, max.y() + d.y());

    if (d.z() < 0.0f)
        min.setIndex(0, min.z() + d.z());
    else
        max.setIndex(0, max.z() + d.z());

    b.setMinBounds(min);
    b.setMaxBounds(max);
    m_nodes[proxyId].aabb = b;

    insertLeaf(proxyId);
    return true;
}

template <typename U>
void BHTree<U>::insertLeaf(s32 leaf) {
    ++m_insertionCount;

    if (m_root == BH::nullNode) {
        m_root = leaf;
        m_nodes[m_root].parent = BH::nullNode;
        return;
    }

    // Find the best sibling for this node
    AABB leafAABB = m_nodes[leaf].aabb;
    s32 index = m_root;
    while (m_nodes[index].isLeaf() == false) {
        s32 child1 = m_nodes[index].child1;
        s32 child2 = m_nodes[index].child2;
        real area = m_nodes[index].aabb.getPerimeter();

        AABB combinedAABB;
        combinedAABB.combine(leafAABB, m_nodes[index].aabb);
        real combinedArea = combinedAABB.getPerimeter();

        // Cost of creating a new parent for this node and the new leaf
        real cost = 2.0f * combinedArea;

        // Minimum cost of pushing the leaf further down the tree
        real inheritanceCost = 2.0f * (combinedArea - area);

        // Cost of descending into child1
        real cost1;
        if (m_nodes[child1].isLeaf()) {
            AABB aabb;
            aabb.combine(leafAABB, m_nodes[child1].aabb);
            cost1 = aabb.getPerimeter() + inheritanceCost;
        } else {
            AABB aabb;
            aabb.combine(leafAABB, m_nodes[child1].aabb);
            real oldArea = m_nodes[child1].aabb.getPerimeter();
            real newArea = aabb.getPerimeter();
            cost1 = (newArea - oldArea) + inheritanceCost;
        }

        // Cost of descending into child2
        real cost2;
        if (m_nodes[child2].isLeaf()) {
            AABB aabb;
            aabb.combine(leafAABB, m_nodes[child2].aabb);
            cost2 = aabb.getPerimeter() + inheritanceCost;
        } else {
            AABB aabb;
            aabb.combine(leafAABB, m_nodes[child2].aabb);
            real oldArea = m_nodes[child2].aabb.getPerimeter();
            real newArea = aabb.getPerimeter();
            cost2 = newArea - oldArea + inheritanceCost;
        }

        // Descend according to the minimum cost.
        if (cost < cost1 && cost < cost2)
            break;

        // Descend
        if (cost1 < cost2)
            index = child1;
        else
            index = child2;
    }

    s32 sibling = index;

    // Create a new parent.
    s32 oldParent = m_nodes[sibling].parent;
    s32 newParent = allocateNode();
    m_nodes[newParent].parent = oldParent;
    m_nodes[newParent].aabb.combine(leafAABB, m_nodes[sibling].aabb);
    m_nodes[newParent].height = m_nodes[sibling].height + 1;

    if (oldParent != BH::nullNode) {
        // The sibling was not the root.
        if (m_nodes[oldParent].child1 == sibling)
            m_nodes[oldParent].child1 = newParent;
        else
            m_nodes[oldParent].child2 = newParent;

    } else {
        // The sibling was the root.
        m_root = newParent;
    }
    m_nodes[newParent].child1 = sibling;
    m_nodes[newParent].child2 = leaf;
    m_nodes[sibling].parent = newParent;
    m_nodes[leaf].parent = newParent;

    // Walk back up the tree fixing heights and AABBs
    index = m_nodes[leaf].parent;
    while (index != BH::nullNode) {
        index = balance(index);

        s32 child1 = m_nodes[index].child1;
        s32 child2 = m_nodes[index].child2;

        m_nodes[index].height = 1 + Math::Max(m_nodes[child1].height, m_nodes[child2].height);
        m_nodes[index].aabb.combine(m_nodes[child1].aabb, m_nodes[child2].aabb);

        index = m_nodes[index].parent;
    }

}

template <typename U>
void BHTree<U>::removeLeaf(s32 leaf) {
    if (leaf == m_root) {
        m_root = BH::nullNode;
        return;
    }

    s32 parent = m_nodes[leaf].parent;
    s32 grandParent = m_nodes[parent].parent;
    s32 sibling;
    if (m_nodes[parent].child1 == leaf)
        sibling = m_nodes[parent].child2;
    else
        sibling = m_nodes[parent].child1;

    if (grandParent != BH::nullNode) {
        // Destroy parent and connect sibling to grandParent.
        if (m_nodes[grandParent].child1 == parent)
            m_nodes[grandParent].child1 = sibling;
        else
            m_nodes[grandParent].child2 = sibling;
        m_nodes[sibling].parent = grandParent;
        freeNode(parent);

        // Adjust ancestor bounds.
        s32 index = grandParent;
        while (index != BH::nullNode) {
            index = balance(index);

            s32 child1 = m_nodes[index].child1;
            s32 child2 = m_nodes[index].child2;

            m_nodes[child1].aabb.encloses(m_nodes[child2].aabb, m_nodes[index].aabb);
            m_nodes[index].height = 1 + Math::Max(m_nodes[child1].height, m_nodes[child2].height);

            index = m_nodes[index].parent;
        }
    } else {
        m_root = sibling;
        m_nodes[sibling].parent = BH::nullNode;
        freeNode(parent);
    }
}

// Perform a left or right rotation if node A is imbalanced.
// Returns the new root index.
template <typename U>
s32 BHTree<U>::balance(s32 iA) {
    assert(iA != BH::nullNode);

    BH::TreeNode<U>* A = &m_nodes[iA];
    if (A->isLeaf() || A->height < 2)
        return iA;

    s32 iB = A->child1;
    s32 iC = A->child2;

    BH::TreeNode<U>* B = &m_nodes[iB];
    BH::TreeNode<U>* C = &m_nodes[iC];

    s32 balance = C->height - B->height;

    // Rotate C up
    if (balance > 1) {
        s32 iF = C->child1;
        s32 iG = C->child2;
        BH::TreeNode<U>* F = &m_nodes[iF];
        BH::TreeNode<U>* G = &m_nodes[iG];

        // Swap A and C
        C->child1 = iA;
        C->parent = A->parent;
        A->parent = iC;

        // A's old parent should point to C
        if (C->parent != BH::nullNode) {
            if (m_nodes[C->parent].child1 == iA)
                m_nodes[C->parent].child1 = iC;
            else {
                m_nodes[C->parent].child2 = iC;
            }
        } else {
            m_root = iC;
        }

        // Rotate
        if (F->height > G->height) {
            C->child2 = iF;
            A->child2 = iG;
            G->parent = iA;
            A->aabb.combine(B->aabb, G->aabb);
			C->aabb.combine(A->aabb, F->aabb);

            A->height = 1 + Math::Max(B->height, G->height);
            C->height = 1 + Math::Max(A->height, F->height);
        } else {
            C->child2 = iG;
            A->child2 = iF;
            F->parent = iA;
            A->aabb.combine(B->aabb, F->aabb);
			C->aabb.combine(A->aabb, G->aabb);

            A->height = 1 + Math::Max(B->height, F->height);
            C->height = 1 + Math::Max(A->height, G->height);
        }

        return iC;
    }

    // Rotate B up
    if (balance < -1) {
        s32 iD = B->child1;
        s32 iE = B->child2;
        BH::TreeNode<U>* D = &m_nodes[iD];
        BH::TreeNode<U>* E = &m_nodes[iE];

        // Swap A and B
        B->child1 = iA;
        B->parent = A->parent;
        A->parent = iB;

        // A's old parent should point to B
        if (B->parent != BH::nullNode) {
            if (m_nodes[B->parent].child1 == iA)
                m_nodes[B->parent].child1 = iB;
            else {
                m_nodes[B->parent].child2 = iB;
            }
        } else
            m_root = iB;

        // Rotate
        if (D->height > E->height) {
            B->child2 = iD;
            A->child1 = iE;
            E->parent = iA;
			A->aabb.combine(C->aabb, E->aabb);
			B->aabb.combine(A->aabb, D->aabb);

            A->height = 1 + Math::Max(C->height, E->height);
            B->height = 1 + Math::Max(A->height, D->height);
        } else {
            B->child2 = iE;
            A->child1 = iD;
            D->parent = iA;
			A->aabb.combine(C->aabb, D->aabb);
			B->aabb.combine(A->aabb, E->aabb);

            A->height = 1 + Math::Max(C->height, D->height);
            B->height = 1 + Math::Max(A->height, E->height);
        }

        return iB;
    }

    return iA;
}

template <typename U>
s32 BHTree<U>::getHeight() {
    if (m_root == BH::nullNode)
        return 0;

    return m_nodes[m_root].height;
}

template <typename U>
real BHTree<U>::getAreaRatio() const {
    if (m_root == BH::nullNode)
        return 0.0f;

    const BH::TreeNode<U>* root = &m_nodes[m_root];
    real rootArea = root->aabb.getPerimeter();

    real totalArea = 0.0f;
    for (s32 i = 0; i < m_nodes.size(); ++i) {
        const BH::TreeNode<U>* node = &m_nodes[i];
        if (node->height < 0)
            continue;

        totalArea += node->aabb.getPerimeter();
    }

    return totalArea / rootArea;
}

// Compute the height of a sub-tree.
template <typename U>
s32 BHTree<U>::computeHeight(s32 nodeId) const {
    BH::TreeNode<U>* node = &m_nodes[nodeId];

    if (node->isLeaf())
        return 0;

    s32 height1 = computeHeight(node->child1);
    s32 height2 = computeHeight(node->child2);
    return 1 + Math::Max(height1, height2);
}

template <typename U>
s32 BHTree<U>::computeHeight() const {
    s32 height = computeHeight(m_root);
    return height;
}

template <typename U>
s32 BHTree<U>::getMaxBalance() const {
    s32 maxBalance = 0;
    for (s32 i = 0; i < m_nodes.size(); ++i) {
        const BH::TreeNode<U>* node = &m_nodes[i];
        if (node->height <= 1)
            continue;

        s32 child1 = node->child1;
        s32 child2 = node->child2;
        s32 balance = Math::Abs(m_nodes[child2].height - m_nodes[child1].height);
        maxBalance = Math::Max(maxBalance, balance);
    }

    return maxBalance;
}

template <typename U>
void BHTree<U>::rebuildBottomUp() {
    std::vector<s32> nodes(m_nodeCount);
    s32 count = 0;

    // Build array of leaves. Free the rest.
    for (s32 i = 0; i < m_nodes.size(); ++i) {
        if (m_nodes[i].height < 0)
            continue;

        if (m_nodes[i].IsLeaf()) {
            m_nodes[i].parent = BH::nullNode;
            nodes[count] = i;
            ++count;
        } else
            freeNode(i);
    }

    while (count > 1) {
        real minCost = Math::MaxReal;
        s32 iMin = -1, jMin = -1;
        for (s32 i = 0; i < count; ++i) {
            AABB aabbi = m_nodes[nodes[i]].aabb;

            for (s32 j = i + 1; j < count; ++j) {
                AABB aabbj = m_nodes[nodes[j]].aabb;
                AABB b;
                aabbi.encloses(aabbj, b);
                real cost = b.getPerimeter();
                if (cost < minCost) {
                    iMin = i;
                    jMin = j;
                    minCost = cost;
                }
            }
        }

        s32 index1 = nodes[iMin];
        s32 index2 = nodes[jMin];
        BH::TreeNode<U>* child1 = &m_nodes[index1];
        BH::TreeNode<U>* child2 = &m_nodes[index2];

        s32 parentIndex = allocateNode();
        BH::TreeNode<U>* parent = &m_nodes[parentIndex];
        parent->child1 = index1;
        parent->child2 = index2;
        parent->height = 1 + Math::Max(child1->height, child2->height);
        child1->aabb.encloses(child2->aabb, parent->aabb);
        parent->parent = BH::nullNode;

        child1->parent = parentIndex;
        child2->parent = parentIndex;

        nodes[jMin] = nodes[count - 1];
        nodes[iMin] = parentIndex;
        --count;
    }

    m_root = nodes[0];
}

template <typename U>
void BHTree<U>::shiftOrigin(const Vector3& newOrigin) {
    // Build array of leaves. Free the rest.
    for (s32 i = 0; i < m_nodes.size(); ++i) {
        m_nodes[i].aabb.setMinBounds(m_nodes[i].aabb.getMinBounds() - newOrigin);
        m_nodes[i].aabb.setMaxBounds(m_nodes[i].aabb.getMaxBounds() - newOrigin);
    }
}

} // namespace Kepler3D
