cmake_minimum_required(VERSION 3.14)
project(random
    VERSION 1.0.0
    DESCRIPTION "Library for working with random number generators"
    LANGUAGES C
)

#----------------------------------------------------------------------------------------------------------------------
# general settings and options
#----------------------------------------------------------------------------------------------------------------------

include(cmake/utils.cmake)
include(GNUInstallDirs)

string(COMPARE EQUAL "${CMAKE_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}" is_top_level)

# RANDOM_SHARED_LIBS option (undefined by default) can be used to force shared/static build
option(RANDOM_BUILD_TESTS "Build random tests" OFF)
option(RANDOM_BUILD_EXAMPLES "Build random examples" OFF)
option(RANDOM_BUILD_DOCS "Build random documentation" OFF)
option(RANDOM_INSTALL "Generate target for installing random" ${is_top_level})
set_if_undefined(RANDOM_INSTALL_CMAKEDIR "${CMAKE_INSTALL_LIBDIR}/cmake/random" CACHE STRING
    "Install path for random package-related CMake files")

if(DEFINED RANDOM_SHARED_LIBS)
    set(BUILD_SHARED_LIBS ${RANDOM_SHARED_LIBS})
endif()

if(NOT DEFINED CMAKE_BUILD_TYPE AND NOT DEFINED CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

set_if_undefined(CMAKE_C_VISIBILITY_PRESET hidden)
set_if_undefined(CMAKE_CXX_VISIBILITY_PRESET hidden)
set_if_undefined(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

add_library(random) # initialized below
add_library(random::random ALIAS random)

#----------------------------------------------------------------------------------------------------------------------
# random dependencies
#----------------------------------------------------------------------------------------------------------------------

# Search for your dependencies here

#----------------------------------------------------------------------------------------------------------------------
# random sources
#----------------------------------------------------------------------------------------------------------------------

include(GenerateExportHeader)
set(export_file_name "export_shared.h")

if(NOT BUILD_SHARED_LIBS)
    set(export_file_name "export_static.h")
endif()

generate_export_header(random EXPORT_FILE_NAME include/random/${export_file_name})

set(sources
    include/random/export.h

    include/random/buffer_placeholder.h
    include/random/converter.h
    include/random/xor_shift.h
    include/random/rand.h
    include/random/context.h

    src/buffer_placeholder.c
    src/converter.c
    src/xor_shift.c
    src/rand.c
    src/context.c
)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${sources})

#----------------------------------------------------------------------------------------------------------------------
# random target
#----------------------------------------------------------------------------------------------------------------------

include(CMakePackageConfigHelpers)

target_sources(random PRIVATE ${sources})
target_compile_definitions(random PUBLIC "$<$<NOT:$<BOOL:${BUILD_SHARED_LIBS}>>:RANDOM_STATIC_DEFINE>")

target_include_directories(random
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>")

set_target_properties(random PROPERTIES
    SOVERSION ${PROJECT_VERSION_MAJOR}
    VERSION ${PROJECT_VERSION})

if(RANDOM_INSTALL AND NOT CMAKE_SKIP_INSTALL_RULES)
    configure_package_config_file(cmake/random-config.cmake.in random-config.cmake
        INSTALL_DESTINATION "${RANDOM_INSTALL_CMAKEDIR}")

    write_basic_package_version_file(random-config-version.cmake
        COMPATIBILITY SameMajorVersion)

    install(TARGETS random EXPORT random_export
        RUNTIME COMPONENT random
        LIBRARY COMPONENT random NAMELINK_COMPONENT random-dev
        ARCHIVE COMPONENT random-dev
        INCLUDES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
    install(DIRECTORY include/
        TYPE INCLUDE
        COMPONENT random-dev)
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/include/random/${export_file_name}"
        COMPONENT random-dev
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/random")

    set(targets_file "random-shared-targets.cmake")

    if(NOT BUILD_SHARED_LIBS)
        set(targets_file "random-static-targets.cmake")
    endif()

    install(EXPORT random_export
        COMPONENT random-dev
        FILE "${targets_file}"
        DESTINATION "${RANDOM_INSTALL_CMAKEDIR}"
        NAMESPACE random::)

    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/random-config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/random-config-version.cmake"
        COMPONENT random-dev
        DESTINATION "${RANDOM_INSTALL_CMAKEDIR}")

    if(MSVC)
        set(pdb_file "")
        set(pdb_file_destination "")

        if(BUILD_SHARED_LIBS)
            set(pdb_file "$<TARGET_PDB_FILE:random>")
            set(pdb_file_destination "${CMAKE_INSTALL_BINDIR}")
        else()
            # TARGET_PDB_FILE does not work for pdb file generated for static library build, determining it manually
            set(pdb_file "$<TARGET_FILE_DIR:random>/$<TARGET_FILE_PREFIX:random>$<TARGET_FILE_BASE_NAME:random>.pdb")
            set(pdb_file_destination "${CMAKE_INSTALL_LIBDIR}")
        endif()

        install(FILES "${pdb_file}"
            COMPONENT random-dev
            CONFIGURATIONS Debug RelWithDebInfo
            DESTINATION "${pdb_file_destination}"
            OPTIONAL)
    endif()
endif()

#----------------------------------------------------------------------------------------------------------------------
# other targets
#----------------------------------------------------------------------------------------------------------------------

if(RANDOM_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(RANDOM_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(RANDOM_BUILD_DOCS)
    find_package(Doxygen REQUIRED)
    doxygen_add_docs(docs include)
endif()
