cmake_minimum_required(VERSION 3.12)
project(denik_reseni CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# kazdy novy .cpp soubor se musi pridat sem (hlavicky .h ne)
add_executable(zkouska src/main.cpp src/zaznam.cpp src/denik.cpp)
target_compile_options(zkouska PRIVATE -Wall -Wextra -pedantic -g -fsanitize=address,undefined)
target_link_options(zkouska PRIVATE -fsanitize=address,undefined)
