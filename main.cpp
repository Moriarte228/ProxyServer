#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>       // close
#include <cstdio>
#include <iostream>
#include <system_error>
#include <thread>

#include "BlockConnectFilter.h"
#include "ClientSocket.h"
#include "ProxySession.h"
#include "ServerSocket.h"

int main() {
    try {
        ServerSocket  serverSocket(8888);
        BlockConnectFilter filter;

        std::cout << "Proxy started";
        while (true) {
            auto clientSocket = ClientSocket::acceptFrom(serverSocket);
            if (!clientSocket) continue;

            std::thread( [c = std::move(*clientSocket), &filter]() mutable {
                ProxySession proxySession(std::move(c), filter);
                proxySession.run();
            }).detach();
        }
    }
    catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
}
