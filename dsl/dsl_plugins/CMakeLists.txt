cmake_minimum_required(VERSION 3.10)
project(dsl_plugins)

set(CMAKE_CXX_STANDARD 20)

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
    "grammar.js"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
    "src/*.c"
)

find_package(assist_ts REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} assist_core assist_ts)
assist_create_plugin(${PROJECT_NAME}
    persistence [[silent]]
    auto-load [[
assist_ts
]])
