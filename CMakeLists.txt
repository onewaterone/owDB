cmake_minimum_required(VERSION 3.28)
message("-- Set Cmake C++ default use gnu c++ compiler(g++)")
set(CMAKE_CXX_COMPILER "g++" CACHE STRING "C++ compiler")
project(owDBServer VERSION 2027.1.1.3 LANGUAGES CXX)
project(owDBClient VERSION 2027.1.1.3 LANGUAGES CXX)
message("-- Server version 2027.1.1.3")
message("-- Client version 2027.1.1.3")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
message("-- Set binary out directory")
message("-- Set source code directory")

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    message("-- Not set build type,defualt release")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
message("-- Use stand C++ 20")


add_executable(owDBServer
        ${SOURCE_DIR}/server.cpp
)
add_executable(owDBClient
        ${SOURCE_DIR}/client.cpp
)
message("-- Add Server and Client main file")

if(WIN32)
    target_link_libraries(owDBServer ws2_32)
    target_link_libraries(owDBClient ws2_32)
    message("-- Link library about httplib need")
endif()
if(MINGW)
    target_compile_options(owDBServer PRIVATE -Wa,-mbig-obj)
    message("-- Set big file support in Mingw")
endif()
message("-- Start building")
install(TARGETS owDBServer DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Server)
install(TARGETS owDBClient DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Client)