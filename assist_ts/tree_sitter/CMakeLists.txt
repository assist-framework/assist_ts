cmake_minimum_required(VERSION 3.10)
project(tree_sitter)

set(CMAKE_CXX_STANDARD 20)
add_compile_options(-Wall -Wextra -Wpedantic)

include_directories(include/)

add_library(${PROJECT_NAME} SHARED "src/lib.c")

