cmake_minimum_required(VERSION 4.0)
project(tf_idf)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
add_executable(tf_idf src/main.cpp
        src/documents.cpp
        src/documents.hpp
        src/tf_idf.cpp
        src/tf_idf.hpp)
