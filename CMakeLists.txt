cmake_minimum_required(VERSION 3.24)
project(cpp-toolkit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Warning flags, applied only to our own targets (never to third-party code).
add_library(project_warnings INTERFACE)
if(MSVC)
    target_compile_options(project_warnings INTERFACE /W4)
else()
    target_compile_options(project_warnings INTERFACE
        -Wall -Wextra -Wpedantic -Wconversion)
endif()

add_library(cpptoolkit STATIC src/string_utils.cpp)
target_include_directories(cpptoolkit PUBLIC include)
target_link_libraries(cpptoolkit PRIVATE project_warnings)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE cpptoolkit project_warnings)

enable_testing()
add_subdirectory(tests)
