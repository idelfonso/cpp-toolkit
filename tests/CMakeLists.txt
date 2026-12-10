include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.18.0
)

# Use the shared C runtime on Windows/MSVC so GoogleTest matches our targets.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
# We only need the tests, not GoogleTest's own install rules.
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(string_utils_test string_utils_tests.cpp)
target_link_libraries(string_utils_test PRIVATE cpptoolkit project_warnings GTest::gtest_main)
cpptoolkit_enable_clang_tidy(string_utils_test)

include(GoogleTest)
gtest_discover_tests(string_utils_test)
