# Minimum CMake version
cmake_minimum_required(VERSION 3.15)

# Project name and version
project(CythonRest VERSION 1.0)

# Set the build directory at the root level
# This is handled by running: cmake -S . -B build
# No need to set output directories unless you want to customize further

# Example: Set C++ standard (optional)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)

include_directories(src/bindings)
include_directories(src/headers)
include_directories(src/impl)
# include_directories(src/main)

#fetch JSON CPP libraries
FetchContent_Declare(
  jsoncpp
  GIT_REPOSITORY https://github.com/open-source-parsers/jsoncpp.git
  GIT_TAG        1.9.5 # or another stable release
)
FetchContent_MakeAvailable(jsoncpp)

# Link against the necessary libraries
find_package(CURL REQUIRED)

add_executable(RestTemplate src/headers/RestTemplate.h)
target_link_libraries(
  RestTemplate PRIVATE
    CURL::libcurl
    jsoncpp_lib
)

# Add your source files and targets here
add_executable(CythonRest src/main.cpp)
target_link_libraries(
  CythonRest PRIVATE
    CURL::libcurl 
    jsoncpp_lib
)
target_sources(RestTemplate PRIVATE
  src/main.cpp
  src/headers/RestTemplate.h
)
