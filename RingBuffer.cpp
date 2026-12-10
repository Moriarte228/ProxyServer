//
// Created by tvysh on 12/8/26.
//

#include "RingBuffer.h"

#include <cassert>
#include <cstring>

RingBuffer::RingBuffer(): buffer{}, readPos(0), writePos(0) {}

RingBuffer::~RingBuffer() = default;

size_t RingBuffer::getTakenSize() const noexcept {
    return writePos - readPos;
}

size_t RingBuffer::getFreeSize() const noexcept{
    return CAPACITY - getTakenSize();
}

bool RingBuffer::isEmpty() const noexcept{
    return RingBuffer::getTakenSize() == 0;
}

bool RingBuffer::isFull() const noexcept {
    return RingBuffer::getFreeSize() == 0;
}

size_t RingBuffer::getRealReadPos() const noexcept{
    return (CAPACITY - 1) & readPos;
}

size_t RingBuffer::getRealWritePos() const noexcept {
    return (CAPACITY - 1) & writePos;
}

// Возвращает количество заполненных элементов iovec: 0 (пусто), 1 или 2
int RingBuffer::getReadIovec(iovec iov[2], AccessKeyToBuffer) const noexcept {
    if (isEmpty()) {
        return 0;
    }
    iov[0].iov_base = const_cast<char*> (&buffer[getRealReadPos()]);
    size_t upperBound0 = CAPACITY - getRealReadPos();
    if (upperBound0 < getTakenSize()) {
        iov[0].iov_len = upperBound0;
        iov[1].iov_base = const_cast<char*> (&buffer[0]);
        iov[1].iov_len = getTakenSize() - upperBound0;
        return 2;
    }
    else {
        iov[0].iov_len = getTakenSize();
        return 1;
    }
}

int RingBuffer::getWriteIovec(iovec iov[2], AccessKeyToBuffer) noexcept {
    if (isFull()) {
        return 0;
    }
    iov[0].iov_base = const_cast<char*> (&buffer[getRealWritePos()]);
    size_t upperBound0 = CAPACITY - getRealWritePos();
    if (upperBound0 < getFreeSize()) {
        iov[0].iov_len = upperBound0;
        iov[1].iov_base = const_cast<char*> (&buffer[0]);
        iov[1].iov_len = getFreeSize() - upperBound0;
        return 2;
    }
    else {
        iov[0].iov_len = getFreeSize();
        return 1;
    }
}

void RingBuffer::advanceRead(size_t n, AccessKeyToBuffer) noexcept {
    assert(n <= getTakenSize() && "Attempt to advance read out of bounds");
    readPos += n;
}

void RingBuffer::advanceWrite(size_t n, AccessKeyToBuffer) noexcept {
    assert(n <= getFreeSize() && "Attempt to advance write out of bounds");
    writePos += n;
}

size_t RingBuffer::read(std::span<char> str) noexcept{
    iovec iov[2];
    int parts = getReadIovec(iov, RingBuffer::AccessKeyToBuffer());
    if (parts == 0) {
        return 0;
    }
    size_t maxSize = str.size();

    size_t partLen1 = iov[0].iov_len;
    size_t readBytes = std::min(maxSize, partLen1);
    std::memcpy(str.data(), iov[0].iov_base, readBytes);
    advanceRead(readBytes, RingBuffer::AccessKeyToBuffer());
    if ((readBytes == maxSize) || (parts == 1)) {
        return readBytes;
    }

    size_t partLen2 = iov[1].iov_len;
    size_t readRestBytes = std::min(maxSize - readBytes, partLen2);
    std::memcpy(str.data() + readBytes, iov[1].iov_base, readRestBytes);
    advanceRead(readRestBytes, RingBuffer::AccessKeyToBuffer());
    return readBytes + readRestBytes;
}

size_t RingBuffer::write(std::string_view str) noexcept{
    iovec iov[2];
    int parts = getWriteIovec(iov, RingBuffer::AccessKeyToBuffer());
    if (parts == 0) {
        return 0;
    }

    size_t maxSize = str.size();
    size_t partLen1 = iov[0].iov_len;
    size_t writeBytes = std::min(maxSize, partLen1);
    std::memcpy(iov[0].iov_base, str.data(), writeBytes);
    advanceWrite(writeBytes, RingBuffer::AccessKeyToBuffer());
    if ((writeBytes == maxSize) || (parts == 1)) {
        return writeBytes;
    }

    size_t partLen2 = iov[1].iov_len;
    size_t writeRestBytes = std::min(maxSize - writeBytes, partLen2);
    std::memcpy(iov[1].iov_base, str.data() + writeBytes, writeRestBytes);
    advanceWrite(writeRestBytes, RingBuffer::AccessKeyToBuffer());
    return writeBytes + writeRestBytes;
}







