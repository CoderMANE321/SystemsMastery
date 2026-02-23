#pragma once

#include <string>

class TcpServer {
public:
    std::string handle_line(const std::string& line) const;
    int run_once(int port) const;
};
