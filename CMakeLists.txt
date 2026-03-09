cmake_minimum_required(VERSION 4.0)
project(lab3_zad3)

set(CMAKE_CXX_STANDARD 20)

add_executable(lab3_zad3 main.cpp
        zad3_human.h
        zad3_human.cpp
        zad3_student.h
        zad3_student.cpp
        zad3_teacher.h
        zad3_teacher.cpp)
