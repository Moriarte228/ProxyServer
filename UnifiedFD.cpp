//
// Created by tvysh on 12/8/26.
//

#include "UnifiedFD.h"
#include <unistd.h>
#include <utility>

void UnifiedFD::operator=(UnifiedFD &&old) {
    fd = std::exchange(old.fd, -1);
}

UnifiedFD::UnifiedFD(int fd): fd(fd){}

UnifiedFD::~UnifiedFD() {
    close(fd);
}

int UnifiedFD::getFd() const {
    return fd;
}
