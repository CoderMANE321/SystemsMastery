#include "memory_profiler.hpp"

#include <cassert>

int main() {
    MemoryProfiler p;
    p.on_allocate(64);
    p.on_allocate(32);
    p.on_free(16);

    assert(p.live_bytes() == 80);
    assert(p.peak_bytes() == 96);
    return 0;
}
