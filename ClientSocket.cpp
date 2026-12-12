//
// Created by tvysh on 12/8/26.
//

#include "ClientSocket.h"

#include <system_error>

ClientSocket::ClientSocket(sockaddr_in client_addr, int client_fd): client_addr(client_addr), client_fd(client_fd) {}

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
    return ClientSocket(addr, fd);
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

