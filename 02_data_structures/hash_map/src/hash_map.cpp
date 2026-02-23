#include "hash_map.hpp"

HashMap::HashMap(std::size_t buckets) : table_(buckets) {}

std::size_t HashMap::index_for(const std::string& key) const {
    return std::hash<std::string>{}(key) % table_.size();
}

void HashMap::put(const std::string& key, int value) {
    auto& bucket = table_[index_for(key)];
    for (auto& [k, v] : bucket) {
        if (k == key) {
            v = value;
            return;
        }
    }
    bucket.emplace_back(key, value);
    ++size_;
}

std::optional<int> HashMap::get(const std::string& key) const {
    const auto& bucket = table_[index_for(key)];
    for (const auto& [k, v] : bucket) {
        if (k == key) return v;
    }
    return std::nullopt;
}

bool HashMap::erase(const std::string& key) {
    auto& bucket = table_[index_for(key)];
    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (it->first == key) {
            bucket.erase(it);
            --size_;
            return true;
        }
    }
    return false;
}
