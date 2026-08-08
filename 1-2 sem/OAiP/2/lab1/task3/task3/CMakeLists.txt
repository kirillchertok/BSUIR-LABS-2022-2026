cmake_minimum_required(VERSION 3.5)

project(task3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(task3 main.cpp)

install(TARGETS task3
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
