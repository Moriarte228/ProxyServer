//
// Created by tvysh on 12/16/26.
//

#ifndef PROXYYOUTUBESERVER_PROXYSESSION_H
#define PROXYYOUTUBESERVER_PROXYSESSION_H
#include "ClientSocket.h"
#include "IProxyFilter.h"


class ProxySession {
private:
    ClientSocket client_socket;
    IProxyFilter& filter;
    RingBuffer from_client_buffer;
    RingBuffer to_client_buffer;

    static constexpr std::string_view kResponse200 =
        "HTTP/1.1 200 Connection Established\r\n\r\n";

    static constexpr std::string_view kResponse400 =
        "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";

    static constexpr std::string_view kResponse403 =
        "HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";

    static constexpr std::string_view kResponse502 =
        "HTTP/1.1 502 Bad Gateway\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";

    void sendRawResponse(std::string_view response);
public:
    ProxySession(ClientSocket client_socket, IProxyFilter& filter);

    void run();
};


#endif //PROXYYOUTUBESERVER_PROXYSESSION_H
