#minimum for gtest is 3.15
cmake_minimum_required(VERSION 3.15)

project(quant_engine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED true)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${Project_SOURCE_DIR}/include)

add_subdirectory(src)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
