cmake_minimum_required(VERSION 4.1)
project(CPP_Mini_Projects)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(CPP_Mini_Projects
        quad2.cpp
        Simultaneous.cpp
        Student_Grading.cpp
        Student_Grading.h)
