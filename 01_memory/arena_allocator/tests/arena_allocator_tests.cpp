#include "arena_allocator.hpp"

#include <cassert>
#include <cstdint>

int main() {
    ArenaAllocator arena(128);

    void* p1 = arena.allocate(8, 8);
    void* p2 = arena.allocate(16, 16);

    assert(reinterpret_cast<std::uintptr_t>(p1) % 8 == 0);
    assert(reinterpret_cast<std::uintptr_t>(p2) % 16 == 0);
    assert(arena.used() > 0);

    bool threw = false;
    try {
        (void)arena.allocate(1024);
    } catch (...) {
        threw = true;
    }
    assert(threw);

    arena.reset();
    assert(arena.used() == 0);
    return 0;
}
