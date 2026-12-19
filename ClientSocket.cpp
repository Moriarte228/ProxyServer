//
// Created by tvysh on 12/8/26.
//

#include "ClientSocket.h"

#include <memory>
#include <netdb.h>
#include <system_error>

ClientSocket::ClientSocket(int client_fd): client_fd(client_fd) {}

ClientSocket::ClientSocket(UnifiedFD client_fd):  client_fd(std::move(client_fd)){}

std::optional<ClientSocket> ClientSocket::acceptFrom(const ServerSocket &server_socket){
    sockaddr_in addr {};
    socklen_t len = sizeof(addr);
    int fd = (accept(server_socket.getFd(),reinterpret_cast<sockaddr *>(&addr), &len));
    if (fd == -1) {
        if ((errno == EAGAIN) || (errno == EWOULDBLOCK) || (errno == EINTR)) {
            return std::nullopt;
        }
        throw std::system_error(errno, std::system_category(), "Accept failed");
    }
    return ClientSocket(fd);
}

std::optional<ClientSocket> ClientSocket::connectTo(std::string_view host, uint16_t port) {
    addrinfo hints {};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    std::string host_str(host);
    std::string port_str = std::to_string(port);
    addrinfo* raw_res = nullptr;
    int status = ::getaddrinfo(host_str.c_str(), port_str.c_str(), &hints, &raw_res);
    if (status != 0) {
        return std::nullopt;
    }
    auto deleter = [](addrinfo* p) noexcept {::freeaddrinfo(p);};
    std::unique_ptr<addrinfo, decltype(deleter)> res(raw_res, deleter);

    for (auto p = res.get(); p != nullptr; p = p->ai_next  ) {
        UnifiedFD fd (::socket(p->ai_family, p->ai_socktype, p->ai_protocol));
        if (fd.getFd() == -1) {
            continue;
        }
        int status = ::connect(fd.getFd(), p->ai_addr, p->ai_addrlen);
        if (status == 0) {
            return ClientSocket(std::move(fd));
        }
    }
    return std::nullopt;
}

IoStatus ClientSocket::readFromNetIntoBuffer(RingBuffer &buffer) {
    iovec iov[2];
    int parts = buffer.getWriteIovec(iov, RingBuffer::AccessKeyToBuffer());
    if (parts == 0) {
        return IoStatus::BufferFull;
    }
    ssize_t writeBytes = ::readv(client_fd.getFd(), iov, parts);
    if (writeBytes == -1) {
        if ((errno == EAGAIN) || (errno == EWOULDBLOCK) || (errno == EINTR)) {
            return IoStatus::WouldBlock;
        }
        throw std::system_error(errno, std::system_category(), "Reading from Net is Failed");
    }

    if (writeBytes == 0) {
        return IoStatus::Closed;
    }

    buffer.advanceWrite(writeBytes, RingBuffer::AccessKeyToBuffer());
    return IoStatus::Ok;
}

IoStatus ClientSocket::writeInNetFromBuffer(RingBuffer &buffer){
    iovec iov[2];
    int parts = buffer.getReadIovec(iov, RingBuffer::AccessKeyToBuffer());
    if (parts == 0) {
        return IoStatus::BufferEmpty;
    }
    ssize_t readBytes = ::writev(client_fd.getFd(), iov, parts);
    if (readBytes == -1) {
        if ((errno == EAGAIN) || (errno == EWOULDBLOCK) || (errno == EINTR)) {
            return IoStatus::WouldBlock;
        }
        throw std::system_error(errno, std::system_category(), "Writing to Net is Failed");
    }
    buffer.advanceRead(readBytes, RingBuffer::AccessKeyToBuffer());
    return IoStatus::Ok;
}

int ClientSocket::getFd() const noexcept {
    return client_fd.getFd();
}

