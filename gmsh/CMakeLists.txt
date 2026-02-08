set(gmsh_location "/home/jslabon/gmsh-4.15.0-Linux64-sdk")
include_directories(${gmsh_location}/include)
set(LD_LIBRARY_PATH "${gmsh_location}/lib")
add_library(GMSH SHARED IMPORTED)
set_target_properties(GMSH PROPERTIES IMPORTED_LOCATION ${gmsh_location}/lib/libgmsh.so)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../src)
add_library(GEOPROXY GeoProxy.cpp)
target_link_libraries(GEOPROXY PRIVATE GMSH)