cmake_minimum_required(VERSION 3.29)
project(AoC_26)

set(CMAKE_CXX_STANDARD 26)

add_executable(AoC_26
    main.cpp
    Helper/TextHandler.cpp
    Helper/TextHandler.h
)

target_include_directories(AoC_26 PUBLIC
    Helper
)