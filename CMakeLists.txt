cmake_minimum_required(VERSION 3.27)
project(sw_battle_test)

set(CMAKE_CXX_STANDARD 20)

file(GLOB_RECURSE SOURCES src/*.cpp src/*.hpp)
add_executable(sw_battle_test ${SOURCES})

target_include_directories(sw_battle_test PUBLIC src/)

target_compile_definitions(sw_battle_test PRIVATE
	$<$<CONFIG:Debug>:DEBUG>
)

# Tests
option(WITH_TESTS "With Tests" OFF)
if(WITH_TESTS)
	enable_testing()
	find_package(GTest REQUIRED)
	add_subdirectory(tests)
endif()
