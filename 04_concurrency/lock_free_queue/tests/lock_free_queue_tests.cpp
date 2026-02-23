#include "lock_free_queue.hpp"

#include <cassert>

int main() {
    SpscLockFreeQueue<int, 8> q;
    assert(q.push(1));
    assert(q.push(2));
    assert(q.pop().value() == 1);
    assert(q.pop().value() == 2);
    assert(!q.pop().has_value());
    return 0;
}
