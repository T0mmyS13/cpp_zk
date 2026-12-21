cmake_minimum_required(VERSION 3.12)
project(ucet CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ucet main.cpp Transakce.cpp Ucet.cpp)
