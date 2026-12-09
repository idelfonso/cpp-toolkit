cmake_minimum_required(VERSION 3.24)
project(cpp-toolkit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(cpptoolkit STATIC src/string_utils.cpp)
target_include_directories(cpptoolkit PUBLIC include)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE cpptoolkit)

enable_testing()
add_subdirectory(tests)
