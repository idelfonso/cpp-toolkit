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
