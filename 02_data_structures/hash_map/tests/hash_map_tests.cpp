#include "hash_map.hpp"

#include <cassert>

int main() {
    HashMap map(8);
    map.put("a", 1);
    map.put("b", 2);
    map.put("a", 7);

    assert(map.size() == 2);
    assert(map.get("a").value() == 7);
    assert(!map.get("missing").has_value());

    assert(map.erase("b"));
    assert(!map.erase("b"));
    assert(map.size() == 1);
    return 0;
}
