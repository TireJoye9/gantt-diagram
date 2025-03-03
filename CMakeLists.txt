cmake_minimum_required(VERSION 3.30)
project(assignment2gnattdiagram_Tire__1_ C)

set(CMAKE_C_STANDARD 11)

include_directories(assignment2gnattdiagram-Tire)

add_executable(assignment2gnattdiagram_Tire__1_
    assignment2gnattdiagram-Tire/gantt.h
    assignment2gnattdiagram-Tire/ganttDisplay.c
    assignment2gnattdiagram-Tire/main.c)
