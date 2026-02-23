#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>

class ArenaAllocator {
public:
    explicit ArenaAllocator(std::size_t bytes);

    void* allocate(std::size_t bytes, std::size_t alignment = alignof(std::max_align_t));
    void reset() noexcept;
    std::size_t used() const noexcept { return offset_; }
    std::size_t capacity() const noexcept { return capacity_; }

private:
    std::unique_ptr<std::byte[]> buffer_;
    std::size_t capacity_;
    std::size_t offset_;
};
