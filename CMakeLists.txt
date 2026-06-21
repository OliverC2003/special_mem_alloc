cmake_minimum_required(VERSION 3.20)
project(arena_project)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bench
        src/arena.cpp
        src/bst_naive.cpp
        src/bst_arena.cpp
        tests/bench.cpp
        include/arena.h
        include/bst_naive.h
        include/bst_arena.h
        src/arena.cpp
        src/bst_arena.cpp
        src/bst_naive.cpp
        tests/bench.cpp
)
target_include_directories(bench PRIVATE include)
target_compile_options(bench PRIVATE -Wall -Wextra -O2 -g)