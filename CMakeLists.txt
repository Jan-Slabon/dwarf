cmake_minimum_required(VERSION 3.23)


set(CMAKE_BUILD_TYPE Debug)
project(DWARF)
set_property(GLOBAL PROPERTY CXX_STANDARD 23)

add_subdirectory(src)
add_subdirectory(gmsh)

add_executable(DWARF_exec main.cpp)
target_link_libraries(DWARF_exec PRIVATE SRC GEOPROXY)