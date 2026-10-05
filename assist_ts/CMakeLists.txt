cmake_minimum_required(VERSION 3.10)
project(assist_ts)

set(CMAKE_CXX_STANDARD 20)

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
    "src/tree_sitter/lib.c"
)

add_subdirectory(tree_sitter)

find_package(assist_core REQUIRED)
find_package(assist_ast REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} assist_core assist_ast tree_sitter)

assist_create_plugin(${PROJECT_NAME}
    "description=Tree-sitter parser for Assist .ts scene files"
    "persistence=silent"
    "ast-loader=extension=.ts ast=scene")

