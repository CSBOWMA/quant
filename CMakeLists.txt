#Minimum for gtest is 3.15
cmake_minimum_required(VERSION 3.15)

project(quant_engine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED true)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${Project_SOURCE_DIR}/include)

add_subdirectory(src)

#Add option to build examples
option(BUILD_EXAMPLES "Build example programs" OFF)

if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
