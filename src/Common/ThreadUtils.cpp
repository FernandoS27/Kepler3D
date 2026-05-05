#include "Common/ThreadUtils.h"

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

namespace Kepler3D {

void thread_pause() {
  #if __x86_64__
    _mm_pause();
  #elif __aarch64__ && _MSC_VER
    __yield();
  #elif __aarch64__
    asm("yield");
  #endif
}


void SpinLock::lock()
{
    while (lck.test_and_set(std::memory_order_acquire))
      thread_pause();
}

void SpinLock::unlock()
{
    lck.clear(std::memory_order_release);
}

IndexSpinLock::IndexSpinLock(u32 amount) : lcks(amount) {
    reserve(amount);
}
void IndexSpinLock::lock(u32 index)
{
    while (lcks[index]->test_and_set(std::memory_order_acquire))
      thread_pause();
}

void IndexSpinLock::unlock(u32 index)
{
    lcks[index]->clear(std::memory_order_release);
}

void IndexSpinLock::reserve(u32 size) {
    u32 s = static_cast<u32>(lcks.size());
    if (size > s) {
        lcks.reserve(size);
        for(u32 index = s; index < size; index++) {
            lcks.push_back(std::make_unique<std::atomic_flag>());
            lcks.back()->clear();
        }
    }
}

} // Kepler3D
