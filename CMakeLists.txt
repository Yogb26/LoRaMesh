cmake_minimum_required(VERSION 3.20)

project(
    LoRaMeshV4
    VERSION 4.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(LORAMESH_BUILD_TESTS "Build unit tests" ON)
option(LORAMESH_BUILD_EXAMPLES "Build examples" ON)

add_library(loramesh STATIC
    loramesh/base/MACAddress.cpp
    loramesh/base/IPv4Address.cpp
    loramesh/base/IPv6Address.cpp
    loramesh/base/UUID.cpp
    loramesh/base/DeviceID.cpp
    loramesh/config/JsonConfigParser.cpp
    loramesh/bridge/TransportBridge.cpp
    loramesh/frame/CRCPolicy.cpp
    loramesh/frame/FrameCRC.cpp
    loramesh/frame/FrameDecoder.cpp
    loramesh/frame/FrameEncoder.cpp
    loramesh/utils/Error.cpp
    loramesh/utils/Version.cpp
)

target_include_directories(loramesh
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(loramesh
    PUBLIC
        LORAMESH_V4=1
        FRAME_ENABLE_CRC=1
)

if(LORAMESH_BUILD_TESTS)
    add_subdirectory(test)
endif()

if(LORAMESH_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
