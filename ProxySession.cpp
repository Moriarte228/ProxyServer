//
// Created by tvysh on 12/16/26.
//

#include "ProxySession.h"

#include <filesystem>
#include <iostream>

void ProxySession::sendRawResponse(std::string_view response) {
    to_client_buffer.write(response);
    while (true) {
        auto status = client_socket.writeInNetFromBuffer(to_client_buffer);
        if (status == IoStatus::BufferEmpty) {
            break; //все отправилось успешно, что буфер уже пуст
        }
        if (status == IoStatus::WouldBlock) {
            continue;
        } else
            break;
    }
}

ProxySession::ProxySession(ClientSocket client_socket, IProxyFilter &filter) : client_socket(std::move(client_socket)),
                                                                               filter(filter) {
}

void ProxySession::run() {
    http::request_parser<http::string_body> parser;
    boost::beast::error_code ec;

    while (!parser.is_done()) {
        int retry_count = 3;
        while (true) {
            IoStatus status = client_socket.readFromNetIntoBuffer(from_client_buffer);
            if (status == IoStatus::Closed) {
                std::cerr << "Client closed connection" << std::endl;
                return;
            }
            if (status == IoStatus::BufferFull) {
                sendRawResponse(kResponse400);
                return;
            }
            if (status == IoStatus::WouldBlock) {
                retry_count--;
                if (retry_count == 0) {
                    std::cerr << "Client connection timed out" << std::endl;
                    return;
                }
                continue;
            }
            if (status == IoStatus::Ok) break;
        }

        iovec iov[2];
        int parts = from_client_buffer.getReadIovec(iov, RingBuffer::AccessKeyToBuffer());
        std::array<boost::asio::const_buffer, 2> buffers{
            boost::asio::buffer(iov[0].iov_base, iov[0].iov_len),
            parts == 2
                ? boost::asio::buffer(iov[1].iov_base, iov[1].iov_len)
                : boost::asio::const_buffer{}
        };

        size_t consumed = parser.put(buffers, ec);
        from_client_buffer.advanceRead(consumed, RingBuffer::AccessKeyToBuffer());
        if (ec && ec != http::error::need_more) {
            sendRawResponse(kResponse400);
            return;
        }
    }
    auto req = parser.release();
    if ((req.method() != http::verb::connect) || (!from_client_buffer.isEmpty())) {
        sendRawResponse(kResponse403);
        return;
    }
    if (filter.onRequest(req) == FilterVerdict::Deny) {
        sendRawResponse(kResponse403);
        return;
    }

    std::string_view target(req.target().data(), req.target().size());
    std::string_view host = target;
    uint16_t port = 443;
    if (size_t colon = target.find(':'); colon != std::string_view::npos) {
        host = target.substr(0, colon);
        std::from_chars(target.data() + colon + 1, target.data() + target.size(), port);
    }

    auto upstream = ClientSocket::connectTo(host, port);
    if (!upstream) {
        sendRawResponse(kResponse502);
        return;
    }
    ClientSocket to_server_socket = (std::move(*upstream));
    sendRawResponse(kResponse200);

    pollfd pfd[2]{};

    pfd[0].fd = to_server_socket.getFd();
    pfd[0].events = POLLIN;
    pfd[1].fd = client_socket.getFd();
    pfd[1].events = POLLIN;

    auto forward = [](ClientSocket& src, ClientSocket& dst, RingBuffer& buffer) -> bool {
        auto io = src.readFromNetIntoBuffer(buffer);
        if (( io == IoStatus::Closed) || (io == IoStatus::BufferFull)) return false;
        while (dst.writeInNetFromBuffer(buffer) == IoStatus::Ok) continue;
        return true;
    };

    while (true) {
        int ready = ::poll(pfd, 2, -1);
        if (ready == -1) {
            if ((errno == EINTR) || (errno == EAGAIN) || (errno == EWOULDBLOCK)) continue;
            std::cerr << "poll() failed" << std::endl;
            break;
        }
        if (pfd[0].revents & (POLLIN | POLLERR | POLLHUP)) {
            if (!forward(to_server_socket, client_socket, to_client_buffer))
                break;
        }
        if (pfd[1].revents & (POLLIN | POLLERR | POLLHUP)) {
            if (!forward(client_socket, to_server_socket, from_client_buffer))
                break;
        }
    }
}
