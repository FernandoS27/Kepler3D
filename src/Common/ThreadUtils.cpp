#include "Common/ThreadUtils.h"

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
