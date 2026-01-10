cmake_minimum_required(VERSION 3.23)

project(DWARF)
set_property(GLOBAL PROPERTY CXX_STANDARD 20)

add_subdirectory(src)
add_subdirectory(gmsh)

add_executable(DWARF_exec main.cpp)
target_link_libraries(DWARF_exec PRIVATE SRC GEOPROXY)