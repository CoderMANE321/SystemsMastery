#include "stream_kv_service.hpp"

#include <sstream>
#include <stdexcept>

StreamKvService::StreamKvService(std::size_t workers, const std::string& wal_path)
    : pool_(workers), store_(wal_path) {}

void StreamKvService::recover() {
    std::lock_guard<std::mutex> lock(store_mu_);
    store_.recover();
}

std::future<std::string> StreamKvService::submit(std::string request) {
    return pool_.submit([this, request = std::move(request)]() { return execute(request); });
}

std::string StreamKvService::execute(const std::string& request) {
    std::istringstream in(request);
    std::string op;
    in >> op;

    if (op == "PING") {
        return "PONG";
    }

    if (op == "SET") {
        std::string key;
        std::string value;
        in >> key;
        std::getline(in >> std::ws, value);
        if (key.empty() || value.empty()) {
            return "ERR usage: SET <key> <value>";
        }
        std::lock_guard<std::mutex> lock(store_mu_);
        store_.set(key, value);
        return "OK";
    }

    if (op == "GET") {
        std::string key;
        in >> key;
        if (key.empty()) {
            return "ERR usage: GET <key>";
        }
        std::lock_guard<std::mutex> lock(store_mu_);
        const auto value = store_.get(key);
        if (!value.has_value()) return "NOT_FOUND";
        return "VALUE " + value.value();
    }

    return "ERR unknown command";
}
