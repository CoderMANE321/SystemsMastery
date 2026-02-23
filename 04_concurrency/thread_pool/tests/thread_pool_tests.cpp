#include "thread_pool.hpp"

#include <cassert>

int main() {
    ThreadPool pool(4);
    auto f1 = pool.submit([] { return 40; });
    auto f2 = pool.submit([] { return 2; });
    assert(f1.get() + f2.get() == 42);
    return 0;
}
