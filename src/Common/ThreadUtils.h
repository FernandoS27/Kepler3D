


#include <atomic>

/////////////////////////////////////////////////////////////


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

void thread_pause() {
  #if __x86_64__
    _mm_pause();
  #elif __aarch64__ && _MSC_VER
    __yield();
  #elif __aarch64__
    asm("yield");
  #endif
}

/////////////////////////////////////////////////////////////
// Code snippet from: http://anki3d.org/spinlock/
// Posted on 20 Jan 2014 by Panagiotis Christopoulos Charitos
// modified to use pause intrinsics.
/////////////////////////////////////////////////////////////
class SpinLock
{
public:
    void lock()
    {
        while (lck.test_and_set(std::memory_order_acquire))
          thread_pause();
    }

    void unlock()
    {
        lck.clear(std::memory_order_release);
    }

private:
    std::atomic_flag lck = ATOMIC_FLAG_INIT;
};
