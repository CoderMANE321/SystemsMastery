#include "mini_kv_store.hpp"

#include <cassert>
#include <cstdio>

int main() {
    const char* path = "mini_kv_wal.log";
    std::remove(path);

    {
        MiniKvStore store(path);
        store.set("user", "42");
        assert(store.get("user").value() == "42");
    }

    {
        MiniKvStore recovered(path);
        recovered.recover();
        assert(recovered.get("user").value() == "42");
    }

    std::remove(path);
    return 0;
}
