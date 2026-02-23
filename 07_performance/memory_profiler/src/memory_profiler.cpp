#include "memory_profiler.hpp"

void MemoryProfiler::on_allocate(std::size_t bytes) {
    live_bytes_ += bytes;
    if (live_bytes_ > peak_bytes_) peak_bytes_ = live_bytes_;
}

void MemoryProfiler::on_free(std::size_t bytes) {
    if (bytes > live_bytes_) {
        live_bytes_ = 0;
        return;
    }
    live_bytes_ -= bytes;
}
