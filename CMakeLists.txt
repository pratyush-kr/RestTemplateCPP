cmake_minimum_required(VERSION 3.15)
project(CythonRest VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ✅ Override Python detection to force Python 3.9
set(Python_EXECUTABLE "/usr/bin/python3.9" CACHE FILEPATH "" FORCE)
set(Python_VERSION "3.9" CACHE STRING "" FORCE)
set(Python_INCLUDE_DIR "/usr/include/python3.9" CACHE PATH "" FORCE)
set(Python_LIBRARY "/usr/lib/x86_64-linux-gnu/libpython3.9.so" CACHE FILEPATH "" FORCE)
set(Python_FIND_STRATEGY "LOCATION" CACHE STRING "" FORCE)
set(Python_FIND_IMPLEMENTATIONS "CPython" CACHE STRING "" FORCE)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

include(FetchContent)

include_directories(src/bindings)
include_directories(src/headers)
include_directories(src/impl)

# JSONCPP
FetchContent_Declare(
  jsoncpp
  GIT_REPOSITORY https://github.com/open-source-parsers/jsoncpp.git
  GIT_TAG        1.9.5
)
FetchContent_MakeAvailable(jsoncpp)

# pybind11
FetchContent_Declare(
  pybind11
  GIT_REPOSITORY https://github.com/pybind/pybind11.git
  GIT_TAG        v3.0.0
)
FetchContent_MakeAvailable(pybind11)

# CURL
find_package(CURL REQUIRED)

pybind11_add_module(
  RestTemplate
  src/bindings/RestTemplateBindings.cpp
)
target_include_directories(RestTemplate PRIVATE /src/headers)
target_link_libraries(RestTemplate PRIVATE pybind11::module CURL::libcurl jsoncpp_lib)


# Targets
add_executable(RestTemplateHdr src/headers/RestTemplate.h)
target_link_libraries(RestTemplateHdr PRIVATE CURL::libcurl jsoncpp_lib)

add_executable(CythonRest src/main.cpp)
target_link_libraries(CythonRest PRIVATE CURL::libcurl jsoncpp_lib)

target_sources(RestTemplateHdr PRIVATE
  src/main.cpp
  src/headers/RestTemplate.h
)
