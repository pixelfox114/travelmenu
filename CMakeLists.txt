cmake_minimum_required(VERSION 4.0)
project(travelmenu)

set(CMAKE_CXX_STANDARD 20)

add_executable(travelmenu main.cpp
        flight.cpp
        flight.h
        user.cpp
        user.h
        testing.cpp
        reservation.cpp
        reservation.h
        system.cpp
        system.h
        validateInt.cpp
        validateInt.h)
