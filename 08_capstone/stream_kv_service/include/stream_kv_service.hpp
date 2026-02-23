#pragma once

#include "mini_kv_store.hpp"
#include "thread_pool.hpp"

#include <future>
#include <mutex>
#include <string>

class StreamKvService {
public:
    StreamKvService(std::size_t workers, const std::string& wal_path);

    void recover();
    std::future<std::string> submit(std::string request);

private:
    std::string execute(const std::string& request);

    ThreadPool pool_;
    MiniKvStore store_;
    std::mutex store_mu_;
};
