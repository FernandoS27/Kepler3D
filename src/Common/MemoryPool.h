#pragma once

#include <utility>
#include <vector>
#include "Common/AlignmentAllocator.h"
#include "Types/Types.h"

namespace Kepler3D {

template <class T, u32 blockSize>
class MemoryPool {
public:
    MemoryPool() : blocks(), freeObjects() {
        blocks.reserve(16);
        freeObjects.reserve(32);
        innerSize = 0;
        numBlocks = 0;
        newBlock();
    }

    MemoryPool(const MemoryPool&) = delete;
    MemoryPool& operator=(const MemoryPool&) = delete;
    MemoryPool(const MemoryPool&&) = delete;
    MemoryPool& operator=(const MemoryPool&&) = delete;

    inline T& operator[](u32 index) {
        return blocks[index / blockSize][index % blockSize];
    }

    u32 insert(const T& object) {
        T* location;
        u32 index;
        getNewObject(location, index);
        (*location) = object; // copy;
        return index;
    }

    template <class... U>
    u32 emplace(U&&... args) {
        T* location;
        u32 index;
        getNewObject(location, index);
        new (location) T(std::forward<U>(args)...);
        return index;
    }

    inline void erase(u32 index) {
        freeObjects.push_back(index);
    }

    inline u32 size() {
        return innerSize;
    }

    inline void clear() {
        innerSize = 0;
        freeObjects.clear();
    }

private:
    void getNewObject(T*& pointer, u32& index) {
        if (freeObjects.size() > 0) {
            index = freeObjects.back();
            freeObjects.pop_back();
            pointer = &(*this)[index];
            return;
        }
        if ((innerSize / blockSize) >= numBlocks)
            newBlock();
        index = innerSize;
        innerSize++;
        pointer = &(*this)[index];
        return;
    }

    void newBlock() {
        static AlignmentAllocator<T, 64> alloc;
        blocks.push_back(alloc.allocate(blockSize));
        numBlocks++;
    }

    std::vector<T*> blocks;
    std::vector<u32> freeObjects;
    u32 numBlocks;
    u32 innerSize;
};

} // namespace Kepler3D
