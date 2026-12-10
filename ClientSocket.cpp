//
// Created by tvysh on 12/8/26.
//

#include "ClientSocket.h"

ClientSocket::ClientSocket(const ServerSocket &server_socket): buffer{}, client_addr{}, client_fd(-1){
    socklen_t len = sizeof(client_addr);
    client_fd = (accept(server_socket.getFd(),reinterpret_cast<sockaddr *>(&client_addr), &len));
}


