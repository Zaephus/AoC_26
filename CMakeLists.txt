cmake_minimum_required(VERSION 3.29)
project(AoC_26)

set(CMAKE_CXX_STANDARD 26)

add_executable(AoC_26
    main.cpp
    Helper/TextHandler.cpp
    Helper/TextHandler.h
    Day_4/Day4.h
    Day_4/Day4.cpp
    Day_5/Day5.h
    Day_5/Day5.cpp
    Day_6/Day6.h
    Day_6/Day6.cpp
)

target_include_directories(AoC_26 PUBLIC
    Helper
)