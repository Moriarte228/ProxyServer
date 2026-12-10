cmake_minimum_required(VERSION 3.16)
project(ProxyYoutubeServer)

set(CMAKE_CXX_STANDARD 20)

add_executable(ProxyYoutubeServer main.cpp
        ServerSocket.h
        ServerSocket.cpp
        UnifiedFD.cpp
        UnifiedFD.h
        ClientSocket.cpp
        ClientSocket.h
        RingBuffer.cpp
        RingBuffer.h)

target_compile_options(ProxyYoutubeServer PRIVATE  -Wall -Wextra -fsanitize=address)
target_link_options(ProxyYoutubeServer PRIVATE -fsanitize=address)
