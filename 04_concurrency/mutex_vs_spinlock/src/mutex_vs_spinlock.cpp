#include "mutex_vs_spinlock.hpp"

#include <thread>
#include <vector>

CounterResult increment_with_mutex(std::size_t threads, std::size_t iters) {
    std::size_t counter = 0;
    std::mutex mu;
    std::vector<std::thread> workers;

    for (std::size_t t = 0; t < threads; ++t) {
        workers.emplace_back([&]() {
            for (std::size_t i = 0; i < iters; ++i) {
                std::lock_guard<std::mutex> lock(mu);
                ++counter;
            }
        });
    }
    for (auto& w : workers) w.join();
    return {counter};
}

CounterResult increment_with_spinlock(std::size_t threads, std::size_t iters) {
    std::size_t counter = 0;
    SpinLock lock;
    std::vector<std::thread> workers;

    for (std::size_t t = 0; t < threads; ++t) {
        workers.emplace_back([&]() {
            for (std::size_t i = 0; i < iters; ++i) {
                lock.lock();
                ++counter;
                lock.unlock();
            }
        });
    }
    for (auto& w : workers) w.join();
    return {counter};
}
