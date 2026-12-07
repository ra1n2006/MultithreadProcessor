cmake_minimum_required(VERSION 4.0)
project(untitled20)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled20
        main.cpp
        config/SubstringSearch.cpp
        thread/ThreadManager.cpp
        logger/Logger.cpp
        config/LineStorage.h
        benchmark/Benchmark.cpp
        benchmark/Benchmark.h
)
