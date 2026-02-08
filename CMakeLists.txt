cmake_minimum_required(VERSION 3.10)
project(HyperLogLogLab)

set(CMAKE_CXX_STANDARD 17)

include_directories(src)

add_executable(hll_lab src/main.cpp)