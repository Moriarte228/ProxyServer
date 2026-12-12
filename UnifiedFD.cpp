//
// Created by tvysh on 12/8/26.
//

#include "UnifiedFD.h"
#include <unistd.h>
#include <utility>

UnifiedFD::UnifiedFD(UnifiedFD &&other) noexcept {
    this->fd = std::exchange(other.fd, -1);
}

UnifiedFD &UnifiedFD::operator=(UnifiedFD &&old) noexcept {
    fd = std::exchange(old.fd, -1);
    return *this;
}

UnifiedFD::UnifiedFD(int fd): fd(fd){}

UnifiedFD::~UnifiedFD() {
    close(fd);
}

int UnifiedFD::getFd() const {
    return fd;
}
