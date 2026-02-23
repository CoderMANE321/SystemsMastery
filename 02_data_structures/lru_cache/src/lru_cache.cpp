#include "lru_cache.hpp"

LruCache::LruCache(std::size_t capacity) : capacity_(capacity) {}

void LruCache::touch(std::list<Entry>::iterator it) {
    usage_.splice(usage_.begin(), usage_, it);
}

void LruCache::put(const std::string& key, int value) {
    if (capacity_ == 0) return;

    auto found = map_.find(key);
    if (found != map_.end()) {
        found->second->value = value;
        touch(found->second);
        return;
    }

    usage_.push_front({key, value});
    map_[key] = usage_.begin();

    if (map_.size() > capacity_) {
        auto last = std::prev(usage_.end());
        map_.erase(last->key);
        usage_.pop_back();
    }
}

std::optional<int> LruCache::get(const std::string& key) {
    auto found = map_.find(key);
    if (found == map_.end()) return std::nullopt;
    touch(found->second);
    return found->second->value;
}
