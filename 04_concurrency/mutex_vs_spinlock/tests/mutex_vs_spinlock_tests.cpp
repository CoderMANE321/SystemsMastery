#include "mutex_vs_spinlock.hpp"

#include <cassert>

int main() {
    const auto m = increment_with_mutex(4, 5000);
    const auto s = increment_with_spinlock(4, 5000);

    assert(m.value == 20000);
    assert(s.value == 20000);
    return 0;
}
