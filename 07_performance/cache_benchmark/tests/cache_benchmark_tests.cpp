#include "cache_benchmark.hpp"

#include <cassert>

int main() {
    const auto r = run_cache_benchmark(1 << 20, 16);
    assert(r.linear_ns > 0);
    assert(r.strided_ns > 0);
    return 0;
}
