cmake_minimum_required(VERSION 3.28)
project(owDB LANGUAGES C CXX)

set(BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(CMAKE_CXX_COMPILER "g++")

set(CMAKE_CXX_STANDARD 23)

add_library(owDBcoreFuncation STATIC
    ${SOURCE_DIR}/lib/Core.cpp
    ${SOURCE_DIR}/lib/Funcation.cpp
    ${SOURCE_DIR}/lib/Errors.cpp
)

add_executable(owDB
        ${SOURCE_DIR}/main.cpp
)
target_link_libraries(owDB owDBcoreFuncation)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    # Debug 模式下启用调试信息
    message(STATUS "当前为 Debug 构建模式")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")
else()
    # Release 模式下启用优化
    message(STATUS "当前为 Release 构建模式")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
endif()
install(TARGETS owDB DESTINATION ${BINARY_DIR})