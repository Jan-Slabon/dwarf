cmake_minimum_required(VERSION 3.23)

project(DWARF)
set_property(GLOBAL PROPERTY CXX_STANDARD 20)
set(gmsh_location "/home/jslabon/gmsh-4.15.0-Linux64-sdk")
include_directories(${gmsh_location}/include)
set(LD_LIBRARY_PATH "${gmsh_location}/lib")
add_library(GMSH SHARED IMPORTED)
set_target_properties(GMSH PROPERTIES IMPORTED_LOCATION ${gmsh_location}/lib/libgmsh.so)

add_subdirectory(src)
add_executable(DWARF_exec main.cpp)
target_link_libraries(DWARF_exec PRIVATE SRC GMSH)