#pragma once

#include <string>

struct HttpRequest {
    std::string method;
    std::string path;
};

class HttpServer {
public:
    HttpRequest parse_request_line(const std::string& request) const;
    std::string build_ok_response(const std::string& body) const;
};
