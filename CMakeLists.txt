cmake_minimum_required(VERSION 3.10)
project(LibraryApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(LibraryApp
    src/main.cpp
    src/Book.h
    src/Library.h
    src/Library.cpp
    src/FileIO.h
    src/FileIO.cpp
    src/Menu.h
    src/Menu.cpp
)