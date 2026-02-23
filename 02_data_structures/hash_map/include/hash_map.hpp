#pragma once

#include <functional>
#include <list>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class HashMap {
public:
    explicit HashMap(std::size_t buckets = 64);

    void put(const std::string& key, int value);
    std::optional<int> get(const std::string& key) const;
    bool erase(const std::string& key);
    std::size_t size() const noexcept { return size_; }

private:
    using Bucket = std::list<std::pair<std::string, int>>;
    std::vector<Bucket> table_;
    std::size_t size_{0};

    std::size_t index_for(const std::string& key) const;
};
