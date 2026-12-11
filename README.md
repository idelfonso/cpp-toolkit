# cpp-toolkit

[![CI](https://github.com/idelfonso/cpp-toolkit/actions/workflows/ci.yml/badge.svg)](https://github.com/idelfonso/cpp-toolkit/actions/workflows/ci.yml)

A small C++20 library of string utilities (`trim`, `split`, `join`), built as a practice project for a professional toolchain: CMake presets, GoogleTest and CTest, compiler warnings, clang-format, clang-tidy, sanitizers and CI.

## Requirements

- CMake 3.24 or newer and [Ninja](https://ninja-build.org/)
- A C++20 compiler. CI builds with GCC 15 and Clang 21.
- Git and network access at configure time, because GoogleTest is fetched with `FetchContent`.
- Optional: `clang-format` and `clang-tidy` for formatting and static analysis.
- Optional: a Linux environment (or WSL on Windows) for the sanitizer preset.

## Build and test

```
cmake --preset debug
cmake --build --preset debug
ctest --test-dir build/debug --output-on-failure
```

Run the demo app with `./build/debug/app` (`app.exe` on Windows). To run part of the test suite, filter by name with `-R`, for example `ctest --test-dir build/debug -R TrimTest`; add `-N` to list the tests without running them.

## Presets

| Preset | What it does | Where |
|---|---|---|
| `debug` | Debug build with Ninja, in `build/debug` | any OS |
| `release` | Release build with Ninja, in `build/release` | any OS |
| `asan` | Debug build with AddressSanitizer and UndefinedBehaviorSanitizer, in `build/asan` | Linux only (hidden on Windows; use WSL) |

The presets do not choose a compiler. To pick one, pass it on the command line, for example `cmake --preset debug -DCMAKE_CXX_COMPILER=clang++`. The `asan` preset also has build and test presets: `cmake --build --preset asan` and `ctest --preset asan`.

## Code quality

- **Warnings:** the `project_warnings` target (`-Wall -Wextra -Wpedantic -Wconversion`) is linked to the project's own targets, not to GoogleTest.
- **Formatting:** `clang-format -i src/*.cpp include/cpptoolkit/*.hpp tests/*.cpp` (style in `.clang-format`).
- **Static analysis:** configure with `-DCPPTOOLKIT_CLANG_TIDY=ON` and build with `clang++` to run clang-tidy (checks in `.clang-tidy`) on the project's own targets.

## Continuous integration

GitHub Actions (`.github/workflows/ci.yml`) builds and tests every push and pull request to `main` on `ubuntu-26.04`, with a matrix of GCC 15 and Clang 21, each with the `debug` and `asan` presets (four jobs).

## Project layout

```
cpp-toolkit/
├── .github/workflows/ci.yml
├── CMakeLists.txt
├── CMakePresets.json
├── .clang-format
├── .clang-tidy
├── include/cpptoolkit/string_utils.hpp
├── src/
│   ├── main.cpp
│   └── string_utils.cpp
└── tests/
    ├── CMakeLists.txt
    └── string_utils_tests.cpp
```

## Notes

### Day 1: CMake foundations

- A **target** (`add_executable`, `add_library`) carries its own sources, include paths, compile options and link dependencies; a **variable** is just a value that CMake substitutes while it processes the files.
- Global `include_directories` is discouraged because it applies to every target in the directory, so settings leak between targets. `target_include_directories` with `PUBLIC`/`PRIVATE`/`INTERFACE` keeps them local and propagates them only to consumers that need them.
- CMake works in stages: **configure** (read `CMakeLists.txt`), **generate** (write the Ninja build files), then **build**. `-S` is the source dir, `-B` the build dir, `-G` the generator.
- Setting `CMAKE_EXPORT_COMPILE_COMMANDS` produces `compile_commands.json`, which tools like clang-tidy and IDEs read.

### Day 2: Libraries and dependencies

- `cpptoolkit` is a **static library** (`add_library(... STATIC)`) with a `string_utils` API (`trim`, `split`, `join`). Its `include/` directory is `PUBLIC`, so any target that links it gets the headers automatically. `app` links it `PRIVATE` because nothing depends on the executable.
- Use **`find_package`** when a dependency is already installed on the system and a shared version is fine. Use **`FetchContent`** when you want the project to build on a clean machine, with the exact version pinned.
- `FetchContent_Declare` records where to get the source and which version. `FetchContent_MakeAvailable` downloads it at configure time and adds it with `add_subdirectory`, which defines the `GTest::gtest_main` target.
- GoogleTest is pinned to the release tag `v1.18.0` rather than a branch, so builds are reproducible. Tests are built with `enable_testing()` and `gtest_discover_tests`, and run with `ctest --test-dir build/debug --output-on-failure`.

### Day 3: Unit testing with GoogleTest and CTest

- `EXPECT_*` records a failure and lets the test continue; `ASSERT_*` aborts the test at the first failure, so use it when later lines depend on the check.
- `TEST` is a standalone test, `TEST_F` shares a fixture class (here `SplitTest`, with a helper to build expected vectors), and `TEST_P` runs one body over a table of values (here `TrimParamTest`, with named cases).
- `gtest_discover_tests` lists the tests in the executable after each build and registers every one as its own CTest entry, so the 25 tests show up individually and no CMake edit is needed when tests are added.
- Useful `ctest` options: `-N` lists tests without running them, `-R <regex>` filters by name, `-j` runs in parallel, and `--output-on-failure` prints the failing test's output.

### Day 4: Warnings, formatting and sanitizers

- **Warnings vs clang-tidy:** `project_warnings` (`-Wall -Wextra -Wpedantic -Wconversion`) is the compiler's view and is linked to our targets only, never to GoogleTest. clang-tidy goes further (bugprone, modernize, performance, readability checks); enable it with `-DCPPTOOLKIT_CLANG_TIDY=ON` and build with `clang++`. Format with `clang-format -i` (`.clang-format`: Google style, 4 spaces, 100 columns).
- **ASan vs UBSan:** AddressSanitizer catches memory errors (heap/stack overflow, use-after-free, leaks); UndefinedBehaviorSanitizer catches things like signed overflow. The `asan` preset builds both with `-fsanitize=address,undefined -fno-omit-frame-pointer` and adds `-fno-sanitize-recover=all`, so undefined behavior aborts the test instead of only printing a message.
- **Where it runs:** MinGW on Windows ships no sanitizer runtimes, so the `asan` preset is Linux-only (hidden on Windows) and I run it from WSL: `cmake --preset asan && cmake --build --preset asan && ctest --preset asan`.
- **ASan report (off-by-one in `join`):** starts with `ERROR: AddressSanitizer: heap-buffer-overflow`, then `READ of size 8`, a stack whose first frame in our code is `cpptoolkit::join ... string_utils.cpp:46`, and `located 8 bytes after 96-byte region` plus the allocation stack. Reading through `std::vector::operator[]` does not reach ASan: libstdc++ assertions abort first with `Assertion '__n < this->size()' failed`, so the demo read through `parts.data()[i]`.
- **UBSan report (signed overflow in `trim`):** a single line, `<file>:<line>:<column>: runtime error: signed integer overflow: 2147483647 + 5 cannot be represented in type 'int'`; set `UBSAN_OPTIONS=print_stacktrace=1` to get a stack trace.

### Day 5: CI, README and weekly review

- **Matrix:** `.github/workflows/ci.yml` runs `compiler: [gcc, clang]` × `preset: [debug, asan]`, which is four jobs. `fail-fast: false` lets every job finish, so one failing combination does not hide the result of the others. The workflow runs on pushes and pull requests to `main`, and can be started by hand (`workflow_dispatch`).
- **Same toolchain as local:** the runner image is pinned to `ubuntu-26.04` and each job installs the exact compiler (`g++-15`, `clang++-21` plus `libclang-rt-21-dev` for the sanitizer runtimes), passing it with `-DCMAKE_CXX_COMPILER` because the presets do not choose one. Each job then runs the same three commands as a local build: configure with the preset, `cmake --build --preset`, and `ctest --output-on-failure`.
- **ASan on CI:** the sanitizer jobs lower `vm.mmap_rnd_bits` to 28 first, because ASan can crash at startup on runners with a high ASLR entropy setting. The workflow also uses `permissions: contents: read`, so the token it gets is read-only.
- **Result:** all four jobs are green on `main`, and the badge at the top of this README shows the status of the latest run.
- **Coursera:** completed module 1 of Microsoft *Advanced C++ Programming and Modern Practices*.
