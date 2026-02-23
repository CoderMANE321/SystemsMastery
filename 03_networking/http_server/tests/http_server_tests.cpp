#include "http_server.hpp"

#include <cassert>

int main() {
    HttpServer server;
    const auto req = server.parse_request_line("GET /health HTTP/1.1\r\n");
    assert(req.method == "GET");
    assert(req.path == "/health");

    const auto response = server.build_ok_response("ok");
    assert(response.find("HTTP/1.1 200 OK") == 0);
    assert(response.find("Content-Length: 2") != std::string::npos);
    assert(response.rfind("ok") == response.size() - 2);
    return 0;
}
