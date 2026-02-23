#pragma once

#include <cstddef>

class MemoryProfiler {
public:
    void on_allocate(std::size_t bytes);
    void on_free(std::size_t bytes);

    std::size_t live_bytes() const noexcept { return live_bytes_; }
    std::size_t peak_bytes() const noexcept { return peak_bytes_; }

private:
    std::size_t live_bytes_{0};
    std::size_t peak_bytes_{0};
};
