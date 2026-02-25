cmake_minimum_required(VERSION 3.31)
project(brm5_pakrac_unity_mapgen_cpp)

set(CMAKE_CXX_STANDARD 26)

add_executable(brm5_pakrac_unity_mapgen_cpp main.cpp
        scripts/script_mkmap.cpp
        scripts/script_mkmap.hpp
        main.h
        scripts/script_merge.cpp
        scripts/script_merge.hpp)

target_include_directories(brm5_pakrac_unity_mapgen_cpp PRIVATE include .)
