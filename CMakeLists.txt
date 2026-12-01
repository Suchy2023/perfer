cmake_minimum_required(VERSION 4.3)

project(perfer)

enable_language(CXX)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

enable_testing()

find_package(GTest CONFIG REQUIRED)

find_package(benchmark CONFIG REQUIRED)

add_executable(main)

target_include_directories(
	main
	PRIVATE
	${CMAKE_SOURCE_DIR}/include
)

target_sources(
	main
	PRIVATE
	main.cpp
)
