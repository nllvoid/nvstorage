cmake_minimum_required(VERSION 3.31)
project(nvstorage C)

set(CMAKE_C_STANDARD 11)

add_library(nvstorage STATIC
        nvstorage.c
)

target_include_directories(nvstorage PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(nvstorage_demo examples.c)
target_link_libraries(nvstorage_demo PRIVATE nvstorage)