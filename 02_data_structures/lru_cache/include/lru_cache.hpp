#pragma once

#include <list>
#include <optional>
#include <string>
#include <unordered_map>

class LruCache {
public:
    explicit LruCache(std::size_t capacity);

    void put(const std::string& key, int value);
    std::optional<int> get(const std::string& key);
    std::size_t size() const noexcept { return map_.size(); }

private:
    struct Entry {
        std::string key;
        int value;
    };

    std::size_t capacity_;
    std::list<Entry> usage_; // front = most recently used
    std::unordered_map<std::string, std::list<Entry>::iterator> map_;

    void touch(std::list<Entry>::iterator it);
};
