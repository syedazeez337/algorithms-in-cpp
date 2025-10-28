project(ch01_arrays LANGUAGES CXX)

add_executable(arrays
  src/main.cpp
  src/arrays_baseline.cpp
  src/arrays_improved.cpp
  src/arrays_optimized.cpp
)

target_include_directories(arrays PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
enable_tracy(arrays)

if(MSVC)
  target_compile_options(arrays PRIVATE /O2)
else()
  target_compile_options(arrays PRIVATE -O2)
endif()
