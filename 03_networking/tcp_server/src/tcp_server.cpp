#include "tcp_server.hpp"

#include <array>
#include <cstring>
#include <string>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

std::string TcpServer::handle_line(const std::string& line) const {
    return "echo:" + line;
}

int TcpServer::run_once(int port) const {
    const int server_fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) return -1;

    int opt = 1;
    ::setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(static_cast<uint16_t>(port));

    if (::bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        ::close(server_fd);
        return -2;
    }
    if (::listen(server_fd, 1) < 0) {
        ::close(server_fd);
        return -3;
    }

    const int client_fd = ::accept(server_fd, nullptr, nullptr);
    if (client_fd < 0) {
        ::close(server_fd);
        return -4;
    }

    std::array<char, 512> buf{};
    const ssize_t n = ::read(client_fd, buf.data(), buf.size());
    if (n > 0) {
        const std::string input(buf.data(), static_cast<std::size_t>(n));
        const auto out = handle_line(input);
        (void)::write(client_fd, out.data(), out.size());
    }

    ::close(client_fd);
    ::close(server_fd);
    return 0;
}
