cmake_minimum_required(VERSION 3.5)

project(field LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(field INTERFACE)

target_include_directories(field INTERFACE ${PROJECT_SOURCE_DIR}/include/)

enable_testing()

add_subdirectory(tests)
