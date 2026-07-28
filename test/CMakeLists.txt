cmake_minimum_required(VERSION 3.20)

add_executable(loramesh_tests
    test_main.cpp
    test_core.cpp
    test_application.cpp
    test_bridge.cpp
)

target_link_libraries(loramesh_tests
    PRIVATE
        loramesh
)

target_include_directories(loramesh_tests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/..
        ${CMAKE_CURRENT_SOURCE_DIR}/../examples
)

add_test(NAME loramesh_tests COMMAND loramesh_tests)
