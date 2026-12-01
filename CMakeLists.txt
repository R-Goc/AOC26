cmake_minimum_required(VERSION 4.0)

project(AOC VERSION 1.0 LANGUAGES CXX)

option(AOC_ENABLE_SANITIZERS "Enable runtime sanitizers" OFF)
if(AXON_ENABLE_SANITIZERS)
  # Also enable -Wlifetime-safety. It's too slow to run in dev builds
  string(APPEND CMAKE_C_FLAGS " -Wlifetime-safety-permissive")
  string(APPEND CMAKE_CXX_FLAGS " -Wlifetime-safety-permissive")
  if(WIN32)
    string(APPEND CMAKE_C_FLAGS " /fsanitize=address")
    string(APPEND CMAKE_CXX_FLAGS " /fsanitize=address")
  else()
    string(APPEND CMAKE_C_FLAGS " -fsanitize=address,undefined -fno-omit-frame-pointer")
    string(APPEND CMAKE_CXX_FLAGS " -fsanitize=address,undefined -fno-omit-frame-pointer")
  endif()
endif()

if(WIN32)
  add_link_options(-prefetch-inputs)
  if(NOT CMAKE_BUILD_TYPE STREQUAL "Release")
    add_link_options(/DEBUG:GHASH)
  endif()
else()
  # compress sections
  add_compile_options(-gz=zstd)
  add_link_options(-Xlinker --compress-debug-sections=zstd)
  # split out debug info in file
  if(CMAKE_C_COMPILER_ID MATCHES "clang")
    add_compile_options(-gsplit-dwarf=single)
  endif()
  if(CMAKE_CXX_COMPILER_ID MATCHES "clang")
    add_compile_options(-Wno-c23-extensions)
  endif()
endif()

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(day_1)
target_sources(day_1 PRIVATE day_1.cpp)
