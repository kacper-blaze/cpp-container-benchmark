cmake_minimum_required(VERSION 3.19)
project(lab5ContainersBenchmark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES *.cpp *.cc *.c)
file(GLOB HEADERS *.h *.hpp)

add_executable(${PROJECT_NAME} ${HEADERS} ${SOURCES})

add_subdirectory(unit_tests)
add_subdirectory(benchmark)
