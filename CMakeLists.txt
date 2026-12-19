cmake_minimum_required(VERSION 3.16)
project(ProxyYoutubeServer)

set(CMAKE_CXX_STANDARD 20)

find_package(Boost REQUIRED)
find_package(Threads REQUIRED)

add_executable(ProxyYoutubeServer main.cpp
        ServerSocket.h
        ServerSocket.cpp
        UnifiedFD.cpp
        UnifiedFD.h
        ClientSocket.cpp
        ClientSocket.h
        RingBuffer.cpp
        RingBuffer.h
        IProxyFilter.h
        BlockConnectFilter.cpp
        BlockConnectFilter.h
        ProxySession.cpp
        ProxySession.h)

target_link_libraries(ProxyYoutubeServer PRIVATE Boost::headers)
target_link_libraries(ProxyYoutubeServer PRIVATE Threads::Threads)

target_compile_options(ProxyYoutubeServer PRIVATE  -Wall -Wextra -fsanitize=address)
target_link_options(ProxyYoutubeServer PRIVATE -fsanitize=address)
