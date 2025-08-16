# Minimum CMake version
cmake_minimum_required(VERSION 3.15)

# Project name and version
project(CythonRest VERSION 1.0)

# Set the build directory at the root level
# This is handled by running: cmake -S . -B build
# No need to set output directories unless you want to customize further

# Example: Set C++ standard (optional)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add your source files and targets here
# Example:
add_executable(CythonRest src/main.cpp)