#include "write_ahead_log.hpp"

#include <cassert>
#include <cstdio>

int main() {
    const char* path = "wal_test.log";
    std::remove(path);

    WriteAheadLog wal(path);
    wal.append("SET a 1");
    wal.append("SET b 2");

    const auto records = wal.replay();
    assert(records.size() == 2);
    assert(records[0] == "SET a 1");
    assert(records[1] == "SET b 2");

    std::remove(path);
    return 0;
}
