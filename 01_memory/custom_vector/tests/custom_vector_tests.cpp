#include "custom_vector.hpp"

#include <cassert>

int main() {
    CustomVector<int> v;
    for (int i = 0; i < 100; ++i) v.push_back(i);

    assert(v.size() == 100);
    assert(v.capacity() >= 100);
    assert(v[0] == 0);
    assert(v[99] == 99);

    bool threw = false;
    try {
        (void)v[100];
    } catch (...) {
        threw = true;
    }
    assert(threw);
    return 0;
}
