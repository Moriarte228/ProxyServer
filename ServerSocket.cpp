//
// Created by tvysh on 12/7/26.
//

#include "ServerSocket.h"

#include <system_error>
#include <arpa/inet.h>

ServerSocket::ServerSocket(int port, std::string address, int pool): fd_server(socket(AF_INET, SOCK_STREAM, 0)),
                                                           port(port), server_addr{} {
    int opt = 1;
    setsockopt(fd_server.getFd(), SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, address.data(), &server_addr.sin_addr);

    if (bind(fd_server.getFd(), reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0) {
        throw std::system_error(errno, std::system_category(), "Binding is failed");
    }

    if (listen(fd_server.getFd(), pool) < 0) {
        throw std::system_error(errno, std::system_category(), "Listening is failed");
    }
}

int ServerSocket::getFd() const {
    return fd_server.getFd();
}

ServerSocket::~ServerSocket() {}
