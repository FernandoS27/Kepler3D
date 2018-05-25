#pragma once

#include <vector>
#include "Common/AlignmentAllocator.h"

namespace std {

template<typename T, size_t Align = 16>
class unordered_vector : public vector<T, AlignmentAllocator<T, Align> > {
public:
  unordered_vector<T, AlignmentAllocator<T, Align>>() : vector<T>() {}
  unordered_vector<T, AlignmentAllocator<T, Align>>(size_t count) : vector<T>(count) {}

  void erase(size_t pos) {
    *this[pos] = this->back();
    this->pop_back();
  }
};

}
