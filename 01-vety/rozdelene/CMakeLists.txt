cmake_minimum_required(VERSION 3.12)
project(cpp_zkouska CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cpp-zkouska src/main.cpp src/veta.cpp src/text.cpp)

if(MSVC)
	target_compile_options(cpp-zkouska PRIVATE /W4)
else()
	target_compile_options(cpp-zkouska PRIVATE -Wall -Wextra -pedantic)
endif()
