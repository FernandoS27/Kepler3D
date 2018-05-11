#pragma once

#include <atomic>

#if _MSC_VER
#include <intrin.h>
#if _M_AMD64
#define __x86_64__ 1
#endif
#if _M_ARM64
#define __aarch64__ 1
#endif
#else
#if __x86_64__
#include <xmmintrin.h>
#endif
#endif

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
