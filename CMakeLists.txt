cmake_minimum_required(VERSION 3.30)
project(assignment2gnattdiagram_Tire_2 C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(assignment2gnattdiagram_Tire_2
        gantt.h
        ganttDisplay.c
        main.c)

