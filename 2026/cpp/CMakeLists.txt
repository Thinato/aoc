cmake_minimum_required(VERSION 3.20)
project(aoc2026 CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # clangd reads build/compile_commands.json
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

# every N.cpp becomes executable dayN; new files are picked up on the next build
file(GLOB days CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/[0-9]*.cpp)
foreach(src ${days})
  get_filename_component(n ${src} NAME_WE)
  add_executable(day${n} ${src})
  target_compile_options(day${n} PRIVATE -Wall -Wextra)
endforeach()
