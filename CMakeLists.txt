cmake_minimum_required(VERSION 3.16)
project(ProxyYoutubeServer)

set(CMAKE_CXX_STANDARD 20)

add_executable(ProxyYoutubeServer main.cpp)

target_compile_options(ProxyYoutubeServer PRIVATE  -Wall -Wextra -fsanitize=address)
target_link_options(ProxyYoutubeServer PRIVATE -fsanitize=address)
