cmake_minimum_required(VERSION 3.10)
project(rms_hft)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(rms src/main.cpp)

add_executable(test_rms tests/test_rms.cpp)
