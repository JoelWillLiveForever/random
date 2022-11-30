cmake_minimum_required(VERSION 3.14)
project(random-generate-100-numbers-by-rand16
    LANGUAGES C CXX
)

include("../../cmake/utils.cmake")
string(COMPARE EQUAL "${CMAKE_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}" is_top_level)

if(is_top_level)
    find_package(random REQUIRED)
endif()

set(sources main.cpp)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${sources})

add_executable(random-generate-100-numbers-by-rand16)
target_sources(random-generate-100-numbers-by-rand16 PRIVATE ${sources})
target_link_libraries(random-generate-100-numbers-by-rand16 PRIVATE random::random)

if(NOT is_top_level)
    win_copy_deps_to_target_dir(random-generate-100-numbers-by-rand16 random::random)
endif()