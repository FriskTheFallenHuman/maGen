cmake_minimum_required(VERSION 3.14)
project(maGen VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(maGen
    src/main.cpp
    src/inputOutput.cpp
)

target_include_directories(maGen PRIVATE include)

target_compile_definitions(maGen PRIVATE
    $<$<CONFIG:Debug>:DEBUG TRACE>
    $<$<CONFIG:Release>:NDEBUG TRACE>
)

# Warnings
if(MSVC)
    target_compile_options(maGen PRIVATE /W4)
else()
    target_compile_options(maGen PRIVATE -Wall -Wextra)
endif()
