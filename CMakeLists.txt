cmake_minimum_required(VERSION 3.10)

project(es_sparse VERSION 0.0.0.1 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)

include_directories(inc)

file(GLOB_RECURSE SOURCES
    src/*.c
)

file(GLOB_RECURSE SOURCES_TEST
    test/*.c test/*.h
)


add_executable(main_test
    ${SOURCES}
    ${SOURCES_TEST}
)
