//
// Created by tvysh on 12/7/26.
//

#ifndef PROXYYOUTUBESERVER_SERVERSOCKET_H
#define PROXYYOUTUBESERVER_SERVERSOCKET_H

#include <string>
#include <netinet/in.h>
#include "UnifiedFD.h"

class ServerSocket {
private:
    UnifiedFD fd_server;
    int port;
    sockaddr_in server_addr;
public:
    ServerSocket(int port, std::string address = "127.0.0.1", int pool = 5);
    ServerSocket operator = (ServerSocket const &) = delete;
    ServerSocket operator = (ServerSocket &&) = delete;
    ServerSocket(ServerSocket const &) = delete;
    ServerSocket(ServerSocket &&) = delete;
    ~ServerSocket();

    int getFd() const;
};
#endif //PROXYYOUTUBESERVER_SERVERSOCKET_H
