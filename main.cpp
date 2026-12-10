#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>       // close
#include <cstdio>
#include <iostream>
#include <system_error>

void setup_server(int fd_server,  const sockaddr_in& serv_addr) {
    if (bind(fd_server, reinterpret_cast<const sockaddr*> (&serv_addr), sizeof(serv_addr))  ) {
        throw std::system_error(errno, std::system_category(), "bind failed");
    }
    if (listen(fd_server, 5) == -1) {
        throw std::system_error(errno, std::system_category(), "listen failed");
    }
}

int main() {
    int fd_server = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(fd_server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    setup_server(fd_server, serv_addr);

    while (true) {
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int accept_client = accept(fd_server, reinterpret_cast<sockaddr*>(&client_addr), &client_len);
        if ( accept_client == -1) {
            throw std::system_error(errno, std::system_category(), "accept failed");
        }
        if (client_len == 0) {
            std::cout << "Connection closed" << "\n";
        }
        else {
            std::cout << "Connection accepted" << "\n";
            
        }
    }

}