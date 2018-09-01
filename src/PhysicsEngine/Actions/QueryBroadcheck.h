#pragma once

#include "PhysicsEngine/Control/PhysicsCommand.h"

namespace Kepler3D {

class CommandQueryBroadcheck : public PhysicsCommand {

private:
    class BroadcheckCallback {
    private:
        u32 checkingNode;
        std::unordered_vector<std::pair<u32, u32>, 64>* pairs;
        BHTree<u32>* tree;
        SpinLock* lock;

    public:
        BroadcheckCallback(u32 checkingNode, Model* model) {
            this->checkingNode = checkingNode;
            this->tree = &model->broadphaseTree;
            this->lock = &model->broadphaseLock;
            this->pairs = &model->broadphaseChecks;
        }
        bool queryCallback(s32 nodeid) {
            u32 collideNode = tree->getUserData(nodeid);
            if (checkingNode == collideNode)
                return true;
            u32 a = checkingNode < collideNode ? checkingNode : collideNode;
            u32 b = checkingNode < collideNode ? collideNode : checkingNode;
            std::pair<u32, u32> p(a, b);
            lock->lock();
            pairs->push_back(p);
            lock->unlock();
            return true;
        }
    };

public:
    CommandQueryBroadcheck(PhysicsEngine* owner, uint32_t priority, Model* model, u32 start, u32 end)
        : PhysicsCommand(owner, priority, {Dependency::None}, {Dependency::Broadphase}) {
        this->start = start;
        this->end = end;
        this->model = model;
    }

    void execute() {
        BHTree<u32>* tree = &model->broadphaseTree;
        PhysicalObject* objects;
        model->accessPhysicalObjects(&objects);
        for (u32 j = start; j < end; j++) {
            if (objects[j].isStatic())
                continue;
            BroadcheckCallback b(j, model);
            const AABB box = objects[j].getBoundingBox();
            tree->query<BroadcheckCallback>(&b, box);
        }
    }

private:
    u32 start;
    u32 end;
    Model* model;
};

} // namespace Kepler3D
