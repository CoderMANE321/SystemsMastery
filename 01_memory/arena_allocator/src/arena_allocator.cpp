#include "arena_allocator.hpp"

ArenaAllocator::ArenaAllocator(std::size_t bytes)
    : buffer_(std::make_unique<std::byte[]>(bytes)), capacity_(bytes), offset_(0) {}

void* ArenaAllocator::allocate(std::size_t bytes, std::size_t alignment) {
    std::uintptr_t base = reinterpret_cast<std::uintptr_t>(buffer_.get());
    std::uintptr_t current = base + offset_;
    std::uintptr_t aligned = (current + alignment - 1) & ~(alignment - 1);
    std::size_t new_offset = static_cast<std::size_t>(aligned - base) + bytes;

    if (new_offset > capacity_) {
        throw std::bad_alloc();
    }

    offset_ = new_offset;
    return reinterpret_cast<void*>(aligned);
}

void ArenaAllocator::reset() noexcept {
    offset_ = 0;
}
