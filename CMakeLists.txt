cmake_minimum_required(VERSION 3.6)

project(kepler C CXX)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/CMakeModules")

include(CreateDirectoryGroups)

#
set (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
# como minimo vamos a usar el estandard C++14
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static")

set(CMAKE_WARN_DEPRECATED ON)

# queremos que lo programacion sea extricta y no utilice comportamiento indefinido
set(KEPLER_CXX_FLAGS
        -Wall
        -Wextra
        -Wno-missing-braces)

set(GLM_STATIC_LIBRARY_ENABLE ON)
