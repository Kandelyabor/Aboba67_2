cmake_minimum_required(VERSION 3.10)
project(Variant8_Trains)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab2
    main.cpp
    Train.h
    Train.cpp
    TrainList.h
    TrainList.cpp
    FileTask.h
    FileTask.cpp
    Exception.h
)
