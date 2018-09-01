#pragma once

#include "Types/Types.h"
#include <atomic>
#include <memory>
#include <vector>

namespace Kepler3D {

void thread_pause();

/////////////////////////////////////////////////////////////
// Code snippet from: http://anki3d.org/spinlock/
// Posted on 20 Jan 2014 by Panagiotis Christopoulos Charitos
// modified to use pause intrinsics.
/////////////////////////////////////////////////////////////
class SpinLock
{
public:
    void lock();
    void unlock();

private:
    std::atomic_flag lck = ATOMIC_FLAG_INIT;
};

class IndexSpinLock
{
public:
    IndexSpinLock(u32 amount);
    void lock(u32 index);
    void unlock(u32 index);
    void reserve(u32 size);

private:
    std::vector<std::unique_ptr<std::atomic_flag>> lcks;
};

} // Kepler3D
