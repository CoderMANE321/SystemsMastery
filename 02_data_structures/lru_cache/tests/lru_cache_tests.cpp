#include "lru_cache.hpp"

#include <cassert>

int main() {
    LruCache cache(2);
    cache.put("a", 1);
    cache.put("b", 2);
    assert(cache.get("a").value() == 1);

    cache.put("c", 3); // evicts b
    assert(!cache.get("b").has_value());
    assert(cache.get("a").value() == 1);
    assert(cache.get("c").value() == 3);
    return 0;
}
