cmake_minimum_required(VERSION 3.20)
project(aralloc CXX)
set(CMAKE_CXX_STANDARD 23)
add_library(arena src/arena.cpp)
target_include_directories(arena PUBLIC src)

add_executable(BaseProg main.cxx)
target_link_libraries(BaseProg PRIVATE arena)
# target_sources(BaseProg PRIVATE main.cxx)
