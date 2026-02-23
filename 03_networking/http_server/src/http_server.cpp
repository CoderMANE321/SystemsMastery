#include "http_server.hpp"

#include <sstream>
#include <stdexcept>

HttpRequest HttpServer::parse_request_line(const std::string& request) const {
    std::istringstream in(request);
    HttpRequest req;
    std::string version;
    in >> req.method >> req.path >> version;
    if (req.method.empty() || req.path.empty() || version.rfind("HTTP/", 0) != 0) {
        throw std::runtime_error("invalid request line");
    }
    return req;
}

std::string HttpServer::build_ok_response(const std::string& body) const {
    return "HTTP/1.1 200 OK\r\nContent-Length: " + std::to_string(body.size()) +
           "\r\nContent-Type: text/plain\r\n\r\n" + body;
}
