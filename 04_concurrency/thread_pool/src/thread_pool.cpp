#include "thread_pool.hpp"

ThreadPool::ThreadPool(std::size_t workers) {
    for (std::size_t i = 0; i < workers; ++i) {
        workers_.emplace_back([this]() {
            while (true) {
                std::function<void()> job;
                {
                    std::unique_lock<std::mutex> lock(mu_);
                    cv_.wait(lock, [this] { return stop_ || !tasks_.empty(); });
                    if (stop_ && tasks_.empty()) return;
                    job = std::move(tasks_.front());
                    tasks_.pop();
                }
                job();
            }
        });
    }
}

ThreadPool::~ThreadPool() {
    {
        std::lock_guard<std::mutex> lock(mu_);
        stop_ = true;
    }
    cv_.notify_all();
    for (auto& worker : workers_) worker.join();
}
