cmake_minimum_required(VERSION 3.28)
set(CMAKE_CXX_COMPILER "g++" CACHE STRING "C++ compiler")
project(owDB VERSION 2026.12.1 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)
set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)


if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(owDBcoreFuncation STATIC
    ${SOURCE_DIR}/lib/Core.cpp
)

include(FetchContent)

FetchContent_Declare(json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)     # 提供 nlohmann_json::nlohmann_json

FetchContent_Declare(httplib
        GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
        GIT_TAG v0.15.3
)
FetchContent_MakeAvailable(httplib)  # 提供 httplib::httplib（自带依赖传播）


add_executable(owDB
        ${SOURCE_DIR}/main.cpp
)
target_link_libraries(owDB PRIVATE
        nlohmann_json::nlohmann_json
        httplib::httplib
)
target_link_libraries(owDB owDBcoreFuncation)

install(TARGETS owDB DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
