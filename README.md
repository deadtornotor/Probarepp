# Probarepp

A simple multithreaded C++ Testing library

## Building

Use cmake to create the solution files

```bash
mkdir build
cd build
cmake ..
make -j
```

## Using with FetchContent

You can pull Probarepp into your project with FetchContent:

```cmake
include(FetchContent)

FetchContent_Declare(probarepp
    GIT_REPOSITORY https://github.com/deadtornotor/Probarepp.git
    GIT_TAG        main
)

FetchContent_MakeAvailable(probarepp)
```

After `FetchContent_MakeAvailable` the following are available to your project:

| Name                | Kind           | Usage                                                         |
| ------------------- | -------------- | ------------------------------------------------------------- |
| probarepp           | static library | The testing library, link this against your test executables  |
| probarepp_main      | static library | Provides a ready made `main()` that runs all registered tests |
| add_probare_test    | CMake function | Wires an existing test target up with probarepp and ctest     |
| create_probare_test | CMake function | Creates a test executable target and wires it up              |

> The CMake functions live in `cmake/ProbareTest.cmake`, which the project
> includes automatically, so they are callable from your own `CMakeLists.txt`
> once Probarepp has been made available.

## CMake Targets

Probare has the option PROBAREPP_TEST set to ON by default, the following will
explain what it does.

| Target         | Usage                                                                |
| -------------- | -------------------------------------------------------------------- |
| probarepp      | The testing library (static)                                         |
| probarepp_main | Static library providing the `main()` entrypoint                     |
| probarepp_test | Test target for probare (self test), built when PROBAREPP_TEST is ON |

Other options: PROBAREPP_SANITIZER (OFF), PROBAREPP_UNITY (OFF), PROBAREPP_TIDY
(ON, clang only), PROBAREPP_PCH (ON).

### Add test executables

The simplest way to add a test executable is `create_probare_test`, which globs
all `.cpp/.c/.h/.hpp` files in a directory and wires the target up with
probarepp and ctest:

```cmake
create_probare_test(my_app_tests DIR tests)
```

An explicit file list can be given with `SOURCES`, `DIR` and `SOURCES` can be
combined, and at least one of the two is required:

```cmake
create_probare_test(my_app_tests SOURCES tests/a.cpp tests/b.cpp)
create_probare_test(my_app_tests DIR tests SOURCES tests/extra.cpp)
```

With the `MAIN` keyword it also links `probarepp_main`, giving you the ready
made entrypoint:

```cmake
create_probare_test(my_app_tests DIR tests MAIN)
```

If you already have a test target you can wire it up with `add_probare_test`:

```cmake
add_executable(my_tests tests/main.cpp)
add_probare_test(my_tests)          # or add_probare_test(my_tests MAIN)
```

> `add_probare_test` applies the project compiler options, links probarepp (and
> probarepp_main with `MAIN`) and registers the target with ctest.

> ctest only picks up tests from directories where `enable_testing()` has been
> called. Probarepp calls it in its own directory (when `PROBAREPP_TEST` is ON),
> but that does not cover your project: call `enable_testing()` in your
> top-level `CMakeLists.txt` if you want `ctest` to run your probarepp test
> targets.

## Macros

This is a list of defines used by this testing library

| Defines               | Parameters                | Explanation                                                   |
| --------------------- | ------------------------- | ------------------------------------------------------------- |
| TEST                  | name                      | Create a Test                                                 |
| TEST_NO_PARALLEL      | name                      | Create a Test that is forced to run serially and not parallel |
| ASSERT_TRUE           | condition                 | Assert something is true                                      |
| ASSERT_FALSE          | condition                 | Assert something is false                                     |
| ASSERT_EQ             | expected, actual          | Assert something is equal                                     |
| ASSERT_NEQ            | expected, actual          | Assert something is not equal                                 |
| ASSERT_GT             | a, b                      | Assert something is greater than a value                      |
| ASSERT_LT             | a, b                      | Assert something is smaller than a value                      |
| ASSERT_GT_EQ          | a, b                      | Assert something is greater or equal to a value               |
| ASSERT_LT_EQ          | a, b                      | Assert something is lower or equal to a value                 |
| ASSERT_FLOAT_EQ       | expected, actual, epsilon | Assert a float value                                          |
| ASSERT_STR_EQ         | expected, actual          | Assert strings are equal                                      |
| ASSERT_MATCH          | string, pattern           | Assert that the string matches the regex pattern              |
| ASSERT_THROW          | statement, exception_type | Assert something throws                                       |
| ASSERT_NO_THROW       | statement                 | Assert something does not throw                               |
| REQUIRE\_\*           | (same as ASSERT\_\*)      | Same checks, but abort the test on failure (see below)        |
| PROBARE_MESSAGE       | message                   | Safely output message (thread safe)                           |
| PROBARE_MESSAGE_ERROR | message                   | Safely output error message (thread safe)                     |

### ASSERT vs REQUIRE

`ASSERT_*` macros record a **warning**: each failure increments the `warnings`
stat, prints a message, and the test **continues** running. `REQUIRE_*` macros
record an **error**: the first failure sets the test's error flag, prints a
message, and the test **returns immediately** (the rest of the test body is
skipped). A test only contributes to the `success` stat when it completes with
neither warnings nor errors.

### Debug breaks

Define **PROBARE_DEBUG** before including probare to trigger a debugger break
(`__debugbreak()` on Windows, `raise(SIGTRAP)` on Linux) whenever an `ASSERT_*`
or `REQUIRE_*` fails. Without it the break is a no-op.

## Globals

Everything is found in the `probare` namespace

| Name            | Type                                         | functionality                                                  |
| --------------- | -------------------------------------------- | -------------------------------------------------------------- |
| test_map()      | `const TestEntryMap &`                       | Returns the map of all registered tests, keyed by (file, name) |
| run_tests()     | `bool run_tests(TestStats &, bool parallel)` | Runs all registered tests, returns true when no errors         |
| send_message()  | function                                     | Thread safe message output (stdout), supports std::format      |
| send_error()    | function                                     | Thread safe error output (stderr), supports std::format        |
| message_mutex() | `std::mutex &`                               | The message mutex used by the library for thread safe output   |

`TestStats` holds three atomic counters: `success`, `warnings` and `error`.

## Entrypoint

Link against `probarepp_main` to use the ready made entrypoint, which runs all
registered tests in parallel and prints a summary.

Alternatively you can define your own entry point and run tests via
`probare::run_tests(stats, parallel)` if `probare` is included

### Parallel

`probare::run_tests(stats, parallel)` takes a `parallel` flag. When `true`,
tests flagged with `TEST_NO_PARALLEL` run first serially, then the remaining
tests run in parallel across `std::thread::hardware_concurrency()` workers. When
`false`, every test runs serially.

## Examples

You can find this in the tests directory

The following test is there to test the basic behaviour of the functionality of
this library

```cpp
#include <probare>

TEST(self_test_sample) // This will create a test named self_test_sample
{
    ASSERT_FLOAT_EQ(0.1 + 0.2, 0.3, 1e-9);
    ASSERT_STR_EQ("abc", std::string("abc"));
    ASSERT_MATCH("file_123.txt", "^file_\\d+\\.txt$");
    ASSERT_TRUE(true);
    ASSERT_FALSE(false);
    ASSERT_TRUE(!false);
    ASSERT_FALSE(!true);

    ASSERT_EQ(5, 2 + 3);
    ASSERT_NEQ(5, 3 + 3);

    ASSERT_THROW(throw std::runtime_error("oops"), std::runtime_error);
    ASSERT_NO_THROW(int x = 42; (void)x;);
}
```

The following test is an example of a non parallel test

```cpp
#include <probare>

TEST_NO_PARALLEL(serial_registration_verification)
{
    bool found = false;

    for (const auto &[key, entry] : probare::test_map()) {
        if (entry.serial) {
            if (key.name == "serial_registration_verification") {
                found = true;
            }
        }
    }

    ASSERT_TRUE(found);
}
```
