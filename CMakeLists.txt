cmake_minimum_required(VERSION 3.16)
project(CornerGrocer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CornerGrocer
        main.cpp
        GroceryTracker.h
        GroceryTracker.cpp)
