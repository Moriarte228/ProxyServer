//
// Created by tvysh on 12/8/26.
//

#ifndef PROXYYOUTUBESERVER_RINGBUFFER_H
#define PROXYYOUTUBESERVER_RINGBUFFER_H
#include <span>
#include <string>
#include <sys/uio.h>

class ClientSocket;
class ProxySession;

class RingBuffer {
private:
    static constexpr size_t CAPACITY = 4096;
    char buffer[CAPACITY];
    size_t readPos;
    size_t writePos;

    size_t getRealReadPos() const noexcept;
    size_t getRealWritePos() const noexcept;

public:
    class AccessKeyToBuffer {
        friend class RingBuffer;
        friend class ClientSocket;
        friend class ProxySession;
        AccessKeyToBuffer() = default;
    };

    RingBuffer();
    RingBuffer(RingBuffer&) = delete;
    RingBuffer& operator=(RingBuffer&) = delete;
    RingBuffer& operator=(RingBuffer&&) = delete;
    ~RingBuffer();

    int getWriteIovec(iovec iov[2], AccessKeyToBuffer) noexcept;
    int getReadIovec(iovec iov[2], AccessKeyToBuffer) const noexcept;
    void advanceRead(size_t n, AccessKeyToBuffer) noexcept;
    void advanceWrite(size_t n, AccessKeyToBuffer) noexcept;

    size_t getTakenSize() const noexcept;
    size_t getFreeSize() const noexcept;
    bool isEmpty() const noexcept;
    bool isFull() const noexcept;
    size_t read(std::span<char> str) noexcept;
    size_t write(std::string_view str) noexcept;
};


#endif //PROXYYOUTUBESERVER_RINGBUFFER_H
