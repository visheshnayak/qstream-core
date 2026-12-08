cmake_minimum_required(VERSION 3.20)

project(qstream_core
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(qstream
    src/main.cpp
    src/protocol.cpp
)

add_executable(type_inspection
    src/type_inspection.cpp
)

add_executable(bitwise
    src/bitwise.cpp
)

add_executable(pointers
    src/pointers.cpp
)

target_include_directories(qstream PRIVATE include)

target_compile_options(qstream PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
)
