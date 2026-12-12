//
// Created by tvysh on 12/8/26.
//

#ifndef PROXYYOUTUBESERVER_UNIFIEDFD_H
#define PROXYYOUTUBESERVER_UNIFIEDFD_H


class UnifiedFD {
private:
    int fd;
    UnifiedFD(UnifiedFD &) = delete;
    void operator=(UnifiedFD &) = delete;
public:
    UnifiedFD(UnifiedFD&& other) noexcept;
    UnifiedFD& operator=(UnifiedFD&& other) noexcept;
    UnifiedFD(int fd);
    ~UnifiedFD();
    int getFd() const;
    void operator=(UnifiedFD &&) noexcept;
};


#endif //PROXYYOUTUBESERVER_UNIFIEDFD_H
