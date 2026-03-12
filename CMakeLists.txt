cmake_minimum_required(VERSION 3.14)
project(maGen VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(maGen)

set(SOURCE_FILES
	src/imageUtils.cpp
	src/inputOutput.cpp
	src/main.cpp)

source_group("Sources" FILES ${SOURCE_FILES})
target_sources(maGen PRIVATE ${SOURCE_FILES})

set(SOURCE_FILES
	inc/imageUtils.h
	inc/inputOutput.h
	inc/version.h)

source_group("Headers" FILES ${SOURCE_FILES})
target_sources(maGen PRIVATE ${SOURCE_FILES})

set(SOURCE_FILES
	inc/stb_image.h
	inc/stb_image_resize2.h
	inc/stb_image_write.h)

source_group("Headers//Stb" FILES ${SOURCE_FILES})
target_sources(maGen PRIVATE ${SOURCE_FILES})

target_include_directories(maGen PRIVATE inc)

# Warnings
if(MSVC)
	target_compile_options(maGen PRIVATE /W4)
else()
	target_compile_options(maGen PRIVATE -Wall -Wextra)
endif()
