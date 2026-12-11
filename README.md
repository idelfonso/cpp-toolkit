# cpp-toolkit

[![CI](https://github.com/idelfonso/cpp-toolkit/actions/workflows/ci.yml/badge.svg)](https://github.com/idelfonso/cpp-toolkit/actions/workflows/ci.yml)

A small C++20 library of string utilities, built as a practice project for a professional C++ toolchain. The code is deliberately simple; the point is the infrastructure around it: CMake presets, dependency management, unit tests, compiler warnings, formatting, static analysis, sanitizers and continuous integration.

## What it provides

The `cpptoolkit` static library exposes three functions in `include/cpptoolkit/string_utils.hpp`:

- `trim(text)` returns a view of `text` without leading and trailing whitespace.
- `split(text, delimiter)` splits on every occurrence of the delimiter and keeps empty fields.
- `join(parts, separator)` joins strings with a separator between each pair.

A small demo executable (`app`) links the library, and the tests in `tests/` use GoogleTest.

## Quick start

```
cmake --preset debug
cmake --build --preset debug
ctest --test-dir build/debug --output-on-failure
```

This needs CMake 3.24 or newer, Ninja, a C++20 compiler and network access at configure time (GoogleTest is fetched with `FetchContent`). CI builds with GCC 15 and Clang 21 on Ubuntu, in Debug and with AddressSanitizer plus UndefinedBehaviorSanitizer.
