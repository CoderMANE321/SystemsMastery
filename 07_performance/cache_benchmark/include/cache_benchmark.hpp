#pragma once

#include <cstddef>

struct BenchmarkResult {
    long long linear_ns;
    long long strided_ns;
};

BenchmarkResult run_cache_benchmark(std::size_t n, std::size_t stride);
