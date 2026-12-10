//
// Created by tvysh on 12/8/26.
//

#ifndef PROXYYOUTUBESERVER_CLIENTSOCKET_H
#define PROXYYOUTUBESERVER_CLIENTSOCKET_H
#include "ServerSocket.h"
#include "UnifiedFD.h"


class ClientSocket {
private:
    sockaddr_in client_addr;
    UnifiedFD client_fd;
    char buffer[4096];
public:
    ClientSocket(const ServerSocket& server_socket);
    std::string readResponse();
    void send_response(std::string response);
    ~ClientSocket();
};


#endif //PROXYYOUTUBESERVER_CLIENTSOCKET_H
