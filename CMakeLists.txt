# CMakeLists file based on project template repository: https://github.com/legerch/projects-template
## Template file version: 2026-12-04

cmake_minimum_required(VERSION 3.28)

# Set project configuration (shared by application and all its dependencies)
set(PROJECT_VERSION_MIN_MACOS "12.0")   # Minimum supported MacOS version, format "major.minor"
set(CMAKE_OSX_DEPLOYMENT_TARGET "${PROJECT_VERSION_MIN_MACOS}" CACHE STRING "Minimum MacOS version to target")

## Generic properties
project(QWlanAppRoot LANGUAGES CXX)

## C++ standard: same for application and its dependencies
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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
