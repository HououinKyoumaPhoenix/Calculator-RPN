
cmake_minimum_required(VERSION 3.25)

# ============================================================
# PROJECT
# ============================================================

project(TemplateProject
    VERSION 1.0.0
    DESCRIPTION "Universal C++26 project template"
    LANGUAGES CXX
)

# ============================================================
# USER OPTIONS
# ============================================================

# Type of build:
# EXECUTABLE - application
# STATIC     - static library
# SHARED     - shared library

set(PROJECT_BUILD_TYPE "EXECUTABLE" CACHE STRING
    "Build type: EXECUTABLE, STATIC or SHARED")

set_property(CACHE PROJECT_BUILD_TYPE PROPERTY STRINGS
    EXECUTABLE STATIC SHARED
)

option(PROJECT_ENABLE_TESTS
    "Enable unit tests" OFF
)

option(PROJECT_ENABLE_WARNINGS
    "Enable strict compiler warnings" ON
)

option(PROJECT_ENABLE_EXTERNAL_LIBS
    "Allow external dependencies" ON
)

# ============================================================
# C++ STANDARD
# ============================================================

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED OFF)
set(CMAKE_CXX_EXTENSIONS OFF)

# Принудительно включаем флаг C++26, если CMake (версии 3.25) его еще не знает
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-std=c++26)
elseif(MSVC)
    add_compile_options(/std:c++latest)
endif()

# ============================================================
# SOURCE FILES
# ============================================================

file(GLOB PROJECT_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/*.cpp"
)

file(GLOB PROJECT_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/Inc/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Inc/*.hpp"
)

if(NOT PROJECT_SOURCES)
    message(FATAL_ERROR
        "No .cpp files found in Src directory!")
endif()

# ============================================================
# BUILD TARGET
# ============================================================

if(PROJECT_BUILD_TYPE STREQUAL "EXECUTABLE")

    add_executable(${PROJECT_NAME}
        ${PROJECT_SOURCES}
        ${PROJECT_HEADERS}
    )

elseif(PROJECT_BUILD_TYPE STREQUAL "STATIC")

    add_library(${PROJECT_NAME} STATIC
        ${PROJECT_SOURCES}
        ${PROJECT_HEADERS}
    )

elseif(PROJECT_BUILD_TYPE STREQUAL "SHARED")

    add_library(${PROJECT_NAME} SHARED
        ${PROJECT_SOURCES}
        ${PROJECT_HEADERS}
    )

else()

    message(FATAL_ERROR
        "Unknown PROJECT_BUILD_TYPE: ${PROJECT_BUILD_TYPE}"
    )

endif()

# ============================================================
# INCLUDE DIRECTORIES
# ============================================================

target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Inc>
        $<INSTALL_INTERFACE:include>
)

# ============================================================
# COMPILER WARNINGS
# ============================================================

if(PROJECT_ENABLE_WARNINGS)

    if(MSVC)

        target_compile_options(${PROJECT_NAME} PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
        )

    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")

        target_compile_options(${PROJECT_NAME} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wsign-conversion
            -Wshadow
            -Wnon-virtual-dtor
            -Wold-style-cast
        )

    endif()

endif()

# ============================================================
# EXTERNAL LIBRARIES
# ============================================================

if(PROJECT_ENABLE_EXTERNAL_LIBS)

    # Example:
    #
    # find_package(fmt CONFIG REQUIRED)
    # target_link_libraries(${PROJECT_NAME} PRIVATE fmt::fmt)

endif()

# ============================================================
# TESTS
# ============================================================

if(PROJECT_ENABLE_TESTS)

    enable_testing()

    if(NOT PROJECT_BUILD_TYPE STREQUAL "EXECUTABLE")

        message(FATAL_ERROR
            "Tests configuration needs a separate test executable "
            "when the main target is a library."
        )

    endif()

    add_executable(${PROJECT_NAME}_tests
        Tests/test_main.cpp
    )

    target_link_libraries(${PROJECT_NAME}_tests
        PRIVATE ${PROJECT_NAME}
    )

    add_test(
        NAME ${PROJECT_NAME}_tests
        COMMAND ${PROJECT_NAME}_tests
    )

endif()

# ============================================================
# INFORMATION
# ============================================================

message(STATUS "----------------------------------")
message(STATUS "Project:       ${PROJECT_NAME}")
message(STATUS "C++ standard:  ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler:      ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Build type:    ${PROJECT_BUILD_TYPE}")
message(STATUS "Tests:         ${PROJECT_ENABLE_TESTS}")
message(STATUS "Warnings:      ${PROJECT_ENABLE_WARNINGS}")
message(STATUS "----------------------------------")
