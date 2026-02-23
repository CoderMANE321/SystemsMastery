#include "cache_benchmark.hpp"

#include <chrono>
#include <vector>

BenchmarkResult run_cache_benchmark(std::size_t n, std::size_t stride) {
    std::vector<int> data(n, 1);

    auto now_ns = []() {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(
                   std::chrono::steady_clock::now().time_since_epoch())
            .count();
    };

    volatile std::size_t sink = 0;
    const auto t1 = now_ns();
    for (std::size_t i = 0; i < n; ++i) sink += static_cast<std::size_t>(data[i]);
    const auto t2 = now_ns();

    const auto t3 = now_ns();
    for (std::size_t i = 0; i < n; i += stride) sink += static_cast<std::size_t>(data[i]);
    const auto t4 = now_ns();

    (void)sink;
    return {t2 - t1, t4 - t3};
}
