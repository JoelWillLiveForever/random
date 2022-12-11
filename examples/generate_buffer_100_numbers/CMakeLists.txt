cmake_minimum_required(VERSION 3.14)
project(generate-buffer-100-numbers
    LANGUAGES C CXX
)

include("../../cmake/utils.cmake")
string(COMPARE EQUAL "${CMAKE_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}" is_top_level)

if(is_top_level)
    find_package(random REQUIRED)
endif()

set(sources main.cpp)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${sources})

add_executable(generate-buffer-100-numbers)
target_sources(generate-buffer-100-numbers PRIVATE ${sources})
target_link_libraries(generate-buffer-100-numbers PRIVATE random::random)

if(NOT is_top_level)
    win_copy_deps_to_target_dir(generate-buffer-100-numbers random::random)
endif()