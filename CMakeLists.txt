cmake_minimum_required(VERSION 3.24)
project(cpp-toolkit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Sanitizers (AddressSanitizer + UndefinedBehaviorSanitizer). Used by the `asan` preset.
# -fno-sanitize-recover makes undefined behavior abort, so tests fail instead of just printing.
option(CPPTOOLKIT_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
if(CPPTOOLKIT_SANITIZE)
    set(sanitizer_flags -fsanitize=address,undefined -fno-sanitize-recover=all
                        -fno-omit-frame-pointer)
    add_compile_options(${sanitizer_flags})
    add_link_options(${sanitizer_flags})
endif()

# Warning flags, applied only to our own targets (never to third-party code).
add_library(project_warnings INTERFACE)
if(MSVC)
    target_compile_options(project_warnings INTERFACE /W4)
else()
    target_compile_options(project_warnings INTERFACE
        -Wall -Wextra -Wpedantic -Wconversion)
endif()

# Optional clang-tidy run, applied only to our own targets (never to GoogleTest).
option(CPPTOOLKIT_CLANG_TIDY "Run clang-tidy on the project's own targets" OFF)
if(CPPTOOLKIT_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy REQUIRED)
endif()

function(cpptoolkit_enable_clang_tidy target)
    if(CPPTOOLKIT_CLANG_TIDY)
        set_target_properties(${target} PROPERTIES CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
    endif()
endfunction()

add_library(cpptoolkit STATIC src/string_utils.cpp)
target_include_directories(cpptoolkit PUBLIC include)
target_link_libraries(cpptoolkit PRIVATE project_warnings)
cpptoolkit_enable_clang_tidy(cpptoolkit)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE cpptoolkit project_warnings)
cpptoolkit_enable_clang_tidy(app)

enable_testing()
add_subdirectory(tests)
