cmake_minimum_required(VERSION 3.16)
project(os_lab LANGUAGES C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

find_package(Threads REQUIRED)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -g)
endif()

if(NOT MSVC AND CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(common STATIC src/common.c src/region.c)
target_include_directories(common PUBLIC src/include)
target_link_libraries(common PUBLIC Threads::Threads)
if(UNIX AND NOT APPLE)
    target_link_libraries(common PUBLIC rt)
endif()

function(add_lab_executable target_name)
    add_executable(${target_name} ${ARGN})
    target_link_libraries(${target_name} PRIVATE common)
endfunction()

add_lab_executable(main src/main.c)
add_lab_executable(parent src/parent.c)
add_lab_executable(child src/child.c)

