#pragma once

#include <atomic>
#include <cstddef>
#include <mutex>

class SpinLock {
public:
    void lock() {
        while (flag_.test_and_set(std::memory_order_acquire)) {
        }
    }
    void unlock() { flag_.clear(std::memory_order_release); }

private:
    std::atomic_flag flag_ = ATOMIC_FLAG_INIT;
};

struct CounterResult {
    std::size_t value;
};

CounterResult increment_with_mutex(std::size_t threads, std::size_t iters);
CounterResult increment_with_spinlock(std::size_t threads, std::size_t iters);
