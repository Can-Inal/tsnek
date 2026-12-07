cmake_minimum_required(VERSION 3.20)

project(tsnek LANGUAGES C CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# CMake modules
include(cmake/compile_commands.cmake)

# Snake executable
add_executable(tsnek 
    src/main.cpp
    src/terminal.cpp
    src/snake.cpp
    src/game.cpp
    src/timer.cpp
)

target_include_directories(tsnek PRIVATE "include")

