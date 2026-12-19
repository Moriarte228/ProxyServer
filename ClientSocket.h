//
// Created by tvysh on 12/8/26.
//

#ifndef PROXYYOUTUBESERVER_CLIENTSOCKET_H
#define PROXYYOUTUBESERVER_CLIENTSOCKET_H
#include <optional>

#include "ServerSocket.h"
#include "UnifiedFD.h"
#include "RingBuffer.h"

enum class IoStatus {
    Ok,          // Данные успешно прочитаны/записаны
    Closed,      // Сокет закрыт (EOF)
    WouldBlock,  // Данных пока нет (EAGAIN / EINTR)
    BufferFull,   // В буфере нет свободного места (или нечего отправлять)
    BufferEmpty
};

class ClientSocket {
private:
    UnifiedFD client_fd;

    ClientSocket(int client_fd);
    ClientSocket(UnifiedFD client_fd);

    ClientSocket(const ClientSocket&) = delete;
    ClientSocket& operator=(const ClientSocket&) = delete;
public:
    ClientSocket(ClientSocket &&socket) noexcept = default;
    ClientSocket &operator=(ClientSocket &&socket) noexcept = default;

    static std::optional<ClientSocket> acceptFrom(const ServerSocket& server_socket);
    static std::optional<ClientSocket> connectTo(std::string_view host, uint16_t port);
    IoStatus readFromNetIntoBuffer(RingBuffer& buffer);
    IoStatus writeInNetFromBuffer(RingBuffer& buffer);
    int getFd() const noexcept;
};


#endif //PROXYYOUTUBESERVER_CLIENTSOCKET_H
