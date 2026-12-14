cmake_minimum_required(VERSION 4.0)
project(Tech2_2)

set(CMAKE_CXX_STANDARD 20)

add_executable(Tech2_2 main.cpp
        Exception.h
        Sign.h
        Sign.cpp
        Container.h
        Container.cpp
        TextProcessor.h
        TextProcessor.cpp)
