#include "mini_kv_store.hpp"

#include <sstream>

MiniKvStore::MiniKvStore(std::string wal_path) : wal_(std::move(wal_path)) {}

void MiniKvStore::set(const std::string& key, const std::string& value) {
    wal_.append("SET " + key + " " + value);
    map_[key] = value;
}

std::optional<std::string> MiniKvStore::get(const std::string& key) const {
    auto it = map_.find(key);
    if (it == map_.end()) return std::nullopt;
    return it->second;
}

void MiniKvStore::recover() {
    for (const auto& rec : wal_.replay()) {
        std::istringstream in(rec);
        std::string op, key, value;
        in >> op >> key >> value;
        if (op == "SET") map_[key] = value;
    }
}
