# cpp-toolkit

A C++20 project used to practice a professional toolchain: CMake, testing, sanitizers and CI.

## Build

```
cmake -S . -B build -G Ninja
cmake --build build
```

Requires CMake 3.24 or newer, Ninja and a C++20 compiler.

## Notes

### Day 1: CMake foundations

- A **target** (`add_executable`, `add_library`) carries its own sources, include paths, compile options and link dependencies; a **variable** is just a value that CMake substitutes while it processes the files.
- Global `include_directories` is discouraged because it applies to every target in the directory, so settings leak between targets. `target_include_directories` with `PUBLIC`/`PRIVATE`/`INTERFACE` keeps them local and propagates them only to consumers that need them.
- CMake works in stages: **configure** (read `CMakeLists.txt`), **generate** (write the Ninja build files), then **build**. `-S` is the source dir, `-B` the build dir, `-G` the generator.
- Setting `CMAKE_EXPORT_COMPILE_COMMANDS` produces `compile_commands.json`, which tools like clang-tidy and IDEs read.
