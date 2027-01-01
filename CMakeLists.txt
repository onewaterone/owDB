cmake_minimum_required(VERSION 3.28)
set(CMAKE_CXX_COMPILER "g++" CACHE STRING "C++ compiler")
project(owDBServer VERSION 2026.12.1.26 LANGUAGES CXX)
project(owDBClient VERSION 2026.12.1.1 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)


if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


add_executable(owDBServer
        ${SOURCE_DIR}/main.cpp
)
add_executable(owDBClient
        ${SOURCE_DIR}/src_Client/main.cpp
)

if(WIN32)
    target_link_libraries(owDBServer ws2_32)
    target_link_libraries(owDBClient ws2_32)
endif()
if(MINGW)
    target_compile_options(owDBServer PRIVATE -Wa,-mbig-obj)
endif()
install(TARGETS owDBServer DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Server)
install(TARGETS owDBClient DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Client)
