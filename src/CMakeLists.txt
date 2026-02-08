add_library(SRC hello_world.cpp)
target_include_directories(SRC PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(operators)
add_subdirectory(mesh)
add_subdirectory(function)
add_subdirectory(forms)
target_link_libraries(SRC PRIVATE OPERATORS MESH FUNCTION FORMS)