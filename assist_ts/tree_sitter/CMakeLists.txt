cmake_minimum_required(VERSION 3.10)
project(tree_sitter)

include_directories(include/)

add_library(${PROJECT_NAME} SHARED "src/lib.c")
set_target_properties(${PROJECT_NAME} PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
)

