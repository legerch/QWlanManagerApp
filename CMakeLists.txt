# CMakeLists file based on project template repository: https://github.com/legerch/projects-template
## Template file version: 2026-12-10

cmake_minimum_required(VERSION 3.28)

# Set project configuration (shared by application and all its dependencies)
set(PROJECT_VERSION_MIN_MACOS "12.0")   # Minimum supported MacOS version (project floor, may be raised by Qt requirements), format "major.minor"
set(CMAKE_OSX_DEPLOYMENT_TARGET "${PROJECT_VERSION_MIN_MACOS}" CACHE STRING "Minimum MacOS version to target")

# Create project
project(QWlanAppRoot LANGUAGES CXX)

# Set project properties
## C++ standard: same for application and its dependencies
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

## MacOS: deployment target must not be lower than project or Qt minimum (would crash at runtime on older systems)
## - Raise it to the highest minimum (Qt version is toolchain dependent)
## - Must be done before adding subdirectories so that dependencies use the same target
find_package(QT NAMES Qt6 Qt5 REQUIRED)     # Load Qt CMake specific cfg (set ${QT_VERSION} and Qt minimum requirements)

if(CMAKE_SYSTEM_NAME STREQUAL "Darwin" AND CMAKE_OSX_DEPLOYMENT_TARGET)
    set(PROJECT_MACOS_MIN_REQUIRED "${PROJECT_VERSION_MIN_MACOS}")
    set(PROJECT_MACOS_MIN_QT "not provided")

    if(DEFINED QT_SUPPORTED_MIN_MACOS_VERSION)  # Only on Qt6
        set(PROJECT_MACOS_MIN_QT "${QT_SUPPORTED_MIN_MACOS_VERSION}")

        if(PROJECT_MACOS_MIN_QT VERSION_GREATER PROJECT_MACOS_MIN_REQUIRED)
            set(PROJECT_MACOS_MIN_REQUIRED "${PROJECT_MACOS_MIN_QT}")
        endif()
    endif()

    if(CMAKE_OSX_DEPLOYMENT_TARGET VERSION_LESS PROJECT_MACOS_MIN_REQUIRED)
        string(CONCAT PROJECT_MACOS_MIN_DETAILS
            "  - ${PROJECT_NAME} minimum: ${PROJECT_VERSION_MIN_MACOS}\n"
            "  - Qt ${QT_VERSION} minimum: ${PROJECT_MACOS_MIN_QT}\n"
            "  - Current target: ${CMAKE_OSX_DEPLOYMENT_TARGET}\n"
        )

        message(STATUS "MacOS deployment target raised from ${CMAKE_OSX_DEPLOYMENT_TARGET} to ${PROJECT_MACOS_MIN_REQUIRED}:\n${PROJECT_MACOS_MIN_DETAILS}")
        set(CMAKE_OSX_DEPLOYMENT_TARGET "${PROJECT_MACOS_MIN_REQUIRED}")
    endif()
endif()

# Group all binaries into same folders of build directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")     # Executables and DLLs (Windows)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")     # Shared libraries (Linux/MacOS)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")     # Static libraries (all OSes) and import libraries (Windows)

# Manage dependencies
## Set dependencies options
set(QWLANMANAGER_WINDOWS_COMPAT_PREWIN10 OFF)

## Add subdirectories
add_subdirectory(deps/qlogger)
add_subdirectory(deps/qwlanmanager)
add_subdirectory(deps/toolboxqt)

add_subdirectory(src)
