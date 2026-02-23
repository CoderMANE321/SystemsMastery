#include "stream_kv_service.hpp"

#include <cassert>
#include <cstdio>
#include <future>
#include <string>
#include <vector>

int main() {
    const char* wal_path = "stream_kv_service_test.log";
    std::remove(wal_path);

    {
        StreamKvService service(4, wal_path);

        assert(service.submit("PING").get() == "PONG");
        assert(service.submit("SET user_1 42").get() == "OK");
        assert(service.submit("GET user_1").get() == "VALUE 42");
        assert(service.submit("GET missing").get() == "NOT_FOUND");

        std::vector<std::future<std::string>> futures;
        for (int i = 0; i < 50; ++i) {
            futures.push_back(service.submit("SET k" + std::to_string(i) + " v" + std::to_string(i)));
        }
        for (auto& f : futures) {
            assert(f.get() == "OK");
        }

        assert(service.submit("GET k17").get() == "VALUE v17");
    }

    {
        StreamKvService recovered(2, wal_path);
        recovered.recover();
        assert(recovered.submit("GET user_1").get() == "VALUE 42");
        assert(recovered.submit("GET k49").get() == "VALUE v49");
    }

    std::remove(wal_path);
    return 0;
}
