#pragma once

#include "write_ahead_log.hpp"

#include <optional>
#include <string>
#include <unordered_map>

class MiniKvStore {
public:
    explicit MiniKvStore(std::string wal_path);

    void set(const std::string& key, const std::string& value);
    std::optional<std::string> get(const std::string& key) const;
    void recover();

private:
    std::unordered_map<std::string, std::string> map_;
    WriteAheadLog wal_;
};
