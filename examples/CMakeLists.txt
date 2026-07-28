cmake_minimum_required(VERSION 3.20)

add_executable(loramesh_example_core
    core_interfaces/main.cpp
)

target_link_libraries(loramesh_example_core
    PRIVATE
        loramesh
)

target_include_directories(loramesh_example_core
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/..
)
