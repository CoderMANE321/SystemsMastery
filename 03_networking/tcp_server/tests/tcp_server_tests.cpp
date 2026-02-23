#include "tcp_server.hpp"

#include <cassert>

int main() {
    TcpServer server;
    assert(server.handle_line("hi") == "echo:hi");
    assert(server.handle_line("") == "echo:");
    return 0;
}
