cmake_minimum_required(VERSION 4.0)
project(lab6)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(lab6
        count_equal.h
        employee.cc
        employee.h
        input.cc
        input.h
        main.cc
        record.cc
        record.h
        tasks.cc
        tasks.h
        unique_list.h)
