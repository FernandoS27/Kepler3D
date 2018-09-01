#pragma once

#include <vector>
#include <memory>
#include <string>
#include "Common/AlignmentAllocator.h"

namespace std {

template <typename T, size_t Align = 16>
class unordered_vector : public vector<T, AlignmentAllocator<T, Align>> {
public:
    unordered_vector<T, Align>() : vector<T, AlignmentAllocator<T, Align>>() {}
    unordered_vector<T, Align>(size_t count) : vector<T, AlignmentAllocator<T, Align>>(count) {}

    void erase(size_t pos) {
        memcpy(&(*this)[pos], &this->back(), sizeof(T));
        //(*this)[pos] = this->back();
        this->pop_back();
    }
};

} // namespace std
