cmake_minimum_required(VERSION 3.24)
project(algorithms_in_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default to RelWithDebInfo for profiling
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "" FORCE)
endif()

# Warnings (MSVC vs others)
if(MSVC)
  add_compile_options(/W4 /permissive- /EHsc)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Options
option(ENABLE_TRACY "Enable Tracy profiling" ON)
option(ALLOC_TRACKING "Track allocations via Tracy" OFF)

# Tracy (client only)
add_subdirectory(third_party/tracy EXCLUDE_FROM_ALL)

# Explicit include of the helper (escape $ for PowerShell)
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/TracyOptions.cmake")

# Chapters
add_subdirectory(chapters/01_arrays)
