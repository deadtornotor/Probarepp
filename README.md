# Probarepp

A simple multithreaded C++ Testing library

## Building

Use CMake to build. The simplest setup:

```bash
mkdir build
cd build
cmake ..
make -j
```

The `scripts/` directory wraps the same configure → build → run workflow as
convenience utilities for building on Linux:

```bash
./scripts/configure.sh          # configure a Ninja Multi-Config build in build/
./scripts/build.sh debug        # build the Debug config
./scripts/run.sh                # build (if needed) and run the self-test
./scripts/test.sh               # full check suite (self-test, demos, package round-trip)
```

### configure.sh

Creates the CMake project (default generator: `Ninja Multi-Config`, build dir
`build/`, compilers: `clang`/`clang++`). Keywords:

| Keyword          | Effect                                  |
| ---------------- | --------------------------------------- |
| `clean`          | remove the build dir before configuring |
| `-B <dir>`       | build directory (default `build`)       |
| `-G <generator>` | set the CMake generator                 |
| `clang`          | force `CC=clang` / `CXX=clang++`        |
| `gcc`            | force `CC=gcc` / `CXX=g++`              |
| `c`              | force `CC=cc` / `CXX=c++`               |
| `asan`           | `-DPROBAREPP_SANITIZER=address`         |
| `tsan`           | `-DPROBAREPP_SANITIZER=thread`          |
| `ubsan`          | `-DPROBAREPP_SANITIZER=undefined`       |
| *(other)*        | passed straight through to cmake        |

`CC`/`CXX` default to `clang`/`clang++`; pass `gcc` or `c` to keep the
environment's compilers.

### build.sh

Builds a configured project. Keywords:

| Keyword    | Effect                            |
| ---------- | --------------------------------- |
| `-B <dir>` | build directory (default `build`) |
| `debug`    | `--config Debug`                  |
| `release`  | `--config Release`                |
| `reldeb`   | `--config RelWithDebInfo`         |
| *(other)*  | passed straight through to cmake  |

### run.sh

Runs a built executable (default `probarepp_test`) from the build tree. It
builds first when `build` is given, defaults to the `Debug` config, and forwards
trailing args to the executable:

| Keyword                        | Effect                                  |
| ------------------------------ | --------------------------------------- |
| `build`                        | build before running                    |
| `list`                         | list the built binaries                 |
| `-t <exe>`                     | run a different executable              |
| `debug` / `release` / `reldeb` | select the build-dir config             |
| `--`                           | pass the remaining arguments to the exe |

Binaries live in `build/<Config>/bin/`.

### install.sh

Installs a configured build to a required prefix:

```bash
./scripts/install.sh -p /some/prefix debug
```

| Keyword                        | Effect                    |
| ------------------------------ | ------------------------- |
| `-p <prefix>` / positional     | install prefix (required) |
| `debug` / `release` / `reldeb` | `--config`                |

### test.sh

Configures and builds the project, then runs the full check suite: the
self-test, the demo executables (`probarepp_test_demo`,
`probarepp_test_custom_failure`) including CLI flag checks, and an
installed-package round-trip that configures and builds `projects/consumer`
against a temporary install via `find_package`. Accepts the same `debug` /
`release` / `reldeb` keyword as `build.sh`.

### Dev shell

`scripts/env.sh` opens an interactive shell with `scripts/` prepended to `PATH`
(run it, don't source it):

```bash
./scripts/env.sh
```

To run the self-test through ctest instead of `run.sh`:

```bash
ctest --test-dir build -C Debug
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

## Using the installed package

After installing (`./scripts/install.sh -p <prefix> debug`), consumers can use
`find_package`:

```cmake
find_package(probarepp REQUIRED)   # a version argument is supported

add_executable(my_tests tests/main.cpp)

add_probare_test(my_tests)         # or create_probare_test(...)
```

The package config provides the `probarepp::probarepp` and
`probarepp::probarepp_main` targets plus the `add_probare_test` /
`create_probare_test` helpers. Linking `probarepp` raises consumers to C++20;
pinning a lower standard produces a warning.

## CMake Targets

Probare has the option PROBAREPP_TEST set to ON by default, the following will
explain what it does.

| Target                        | Usage                                                                            |
| ----------------------------- | -------------------------------------------------------------------------------- |
| probarepp                     | The testing library (static)                                                     |
| probarepp_main                | Static library providing the `main()` entrypoint                                 |
| probarepp_test                | Test target for probare (self test), built when PROBAREPP_TEST is ON             |
| probarepp_test_demo           | Demo project (`projects/demo`), built when PROBAREPP_TEST is ON                  |
| probarepp_test_custom_failure | Custom failure demo (`projects/custom_failure`), built when PROBAREPP_TEST is ON |

Other options: PROBAREPP_SANITIZER (OFF), PROBAREPP_UNITY (OFF), PROBAREPP_TIDY
(ON, clang only), PROBAREPP_PCH (ON).

### Add test executables

The simplest way to add a test executable is `create_probare_test`, which globs
all `.cpp/.h/.hpp` files in a directory and wires the target up with probarepp
and ctest:

```cmake
create_probare_test(my_app_tests DIR tests)
```

An explicit file list can be given with `SOURCES`. `DIR` and `SOURCES` can be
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
> but that does not cover your project. Call `enable_testing()` in your
> top-level `CMakeLists.txt` if you want `ctest` to run your probarepp test
> targets.

## Macros

This is a list of defines used by this testing library

| Defines               | Parameters                                | Explanation                                                       |
| --------------------- | ----------------------------------------- | ----------------------------------------------------------------- |
| TEST                  | name                                      | Create a Test                                                     |
| TEST_SERIAL           | name                                      | Create a Test that is forced to run serially and not parallel     |
| PARAM_TEST            | name, parameter declaration               | Declare a parameterized test body (see Parameterized tests)       |
| PARAM_PROVIDER        | name, tuple element types                 | Define a provider returning `std::vector<std::tuple<...>>`        |
| PARAM_BIND            | test, provider                            | Register one instance per provider value, run in parallel         |
| PARAM_BIND_SERIAL     | test, provider                            | Same as PARAM_BIND, but forced to run serially                    |
| ASSERT_TRUE           | condition                                 | Assert something is true                                          |
| ASSERT_FALSE          | condition                                 | Assert something is false                                         |
| ASSERT_EQ             | expected, actual                          | Assert something is equal                                         |
| ASSERT_NEQ            | expected, actual                          | Assert something is not equal                                     |
| ASSERT_GT             | a, b                                      | Assert something is greater than a value                          |
| ASSERT_LT             | a, b                                      | Assert something is smaller than a value                          |
| ASSERT_GT_EQ          | a, b                                      | Assert something is greater or equal to a value                   |
| ASSERT_LT_EQ          | a, b                                      | Assert something is lower or equal to a value                     |
| ASSERT_FLOAT_EQ       | expected, actual, epsilon                 | Assert a float value                                              |
| ASSERT_STR_EQ         | expected, actual                          | Assert strings are equal                                          |
| ASSERT_MATCH          | string, pattern                           | Assert that the string matches the regex pattern                  |
| ASSERT_THROW          | statement, exception_type                 | Assert something throws                                           |
| ASSERT_NO_THROW       | statement                                 | Assert something does not throw                                   |
| REQUIRE\_\*           | Same arguments as the matching ASSERT\_\* | Same checks, but abort the test on failure (see below)            |
| PROBARE_MESSAGE       | message                                   | Safely output message (thread safe)                               |
| PROBARE_MESSAGE_ERROR | message                                   | Safely output error message (thread safe)                         |
| PROBARE_WARNING       | message                                   | Increment the per-thread warning counter and print the message    |
| PROBARE_ERROR         | message                                   | Print the message and end the current test (throws `TestFailure`) |

The defines are thin helpers: each one forwards to a `probare::check_*` function
template parameterized by a severity type — `probare::Warn` for `ASSERT_*` and
`probare::Error` for `REQUIRE_*`. All comparison, formatting and failure
handling lives in those templates, so a failure is a real function call you can
step through in a debugger. The templates live in the `probare` namespace and
can be called directly.

Since the defines are only thin helpers you can define your own failure type and
create custom error behaviour. The check templates are constrained by the
`probare::Failure` concept. A type satisfies it when it has a static `fail()`
(no message) and a formattable `fail(fmt, args...)`. `probare::Warn` and
`probare::Error` both satisfy it:

```cpp
struct MyFailure {
    static void fail() { /* end the check: throw, abort, ... */ }

    template <class... Args>
    static void fail(std::format_string<Args...> fmt, Args &&...args) {
        // format and report, then call fail()
    }
};
```

> `ASSERT_THROW`, `REQUIRE_THROW` and `*_NO_THROW` run their statement inside a
> lambda: `return`, `break` or `goto` in the statement apply to that lambda, not
> the test function.

### ASSERT vs REQUIRE

`ASSERT_*` macros record a **warning**: each failure increments the `warnings`
stat, prints a message, and the test **continues** running. `REQUIRE_*` macros
record an **error**: the first failure prints a message, and the test **returns
immediately** (the rest of the test body is skipped). A test only contributes to
the `success` stat when it completes with neither warnings nor errors.

Warnings are counted **per thread**: the runner resets the counter before each
test and reads it when the test finishes, and since each test runs entirely on
one thread, tests running in parallel never see each other's warnings.
`probare::test_warnings()` returns that counter.

> Note that `ASSERT_*` failures on a thread a test spawns itself increment
> *that* thread's counter and are not attributed to the test.

### Debug breaks

Define **PROBARE_DEBUG** before including probare to trigger a debugger break
(`__debugbreak()` on Windows, `raise(SIGTRAP)` on Linux) whenever an `ASSERT_*`
or `REQUIRE_*` fails. Without it the break is a no-op.

### Parameterized tests

A parameterized test runs the same body once per value supplied by a *provider*.
`PARAM_TEST` declares the body's parameter list, `PARAM_PROVIDER` defines a
function that returns the cases, and `PARAM_BIND` ties them together:

```cpp
#include <probare>

PARAM_TEST(sum_is_commutative, int a, int b)
{
    ASSERT_EQ(a + b, b + a);
}

PARAM_PROVIDER(sum_cases, int, int)
{
    return {{1, 2}, {3, 4}, {5, 6}};
}

PARAM_BIND(sum_is_commutative, sum_cases);
```

`PARAM_TEST(name, ...)` takes the full parameter declaration (`int a, int b`),
so the body uses the declared names directly — no tuple destructuring.
`PARAM_PROVIDER(name, ...)` takes the tuple element types and defines a function
returning `std::vector<std::tuple<...>>`.

`PARAM_BIND` registers **one test instance per provider value**, named
`test/provider[index]` with a 0-based index:

```text
sum_is_commutative/sum_cases[0]
sum_is_commutative/sum_cases[1]
sum_is_commutative/sum_cases[2]
```

Each instance is an ordinary registered test, so `--filter`, `--skip`,
`--shard`, parallel/serial execution and the summary all work unchanged. Because
the instance name contains the test and provider names, a substring filter
selects a whole group (e.g. `--filter sum_is_commutative`).

The provider's element type must match the test's parameter list. a mismatch is
a compile error when the test is bound. A test can be bound to several
providers, and `PARAM_BIND_SERIAL` registers its instances to run serially, like
`TEST_SERIAL`.

## Globals

Everything is found in the `probare` namespace

| Name                      | Type                                                               | functionality                                                                                                                                                                                                |
| ------------------------- | ------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| test_count()              | `size_t`                                                           | Number of registered tests                                                                                                                                                                                   |
| test(size_t)              | `std::pair<TestEntryKey, TestEntry>`                               | Test at index: `.first` = key (`.file`/`.name`), `.second` = entry (`.func`/`.serial`)                                                                                                                       |
| test(TestEntryKey)        | `TestEntry`                                                        | Test for a (file, name) key                                                                                                                                                                                  |
| test_exists(TestEntryKey) | `bool`                                                             | Whether a (file, name) key is registered                                                                                                                                                                     |
| test_select(...)          | `std::vector<TestEntryKey>`                                        | Select tests by filter / skip / shard pattern (see below)                                                                                                                                                    |
| tests(...)                | `std::vector<TestEntry>`                                           | Resolve a list of `TestEntryKey`s into their entries                                                                                                                                                         |
| run_tests()               | `bool run_tests(TestSummary &, const TestOptions &)`               | Run tests; returns true when every selected test completed without errors (false on error or interrupt)                                                                                                      |
| run_tests()               | `bool run_tests(TestSummary &, unsigned int parallel)`             | Convenience overload. `0` forces serial execution, otherwise takes `parallel` count for parallel tests                                                                                                       |
| run_tests()               | `bool run_tests(TestSummary &, bool parallel)`                     | Convenience overload. `0` forces serial execution                                                                                                                                                            |
| current_test()            | `const std::string &`                                              | Name of the test currently running (set by the runner before each test)                                                                                                                                      |
| current_test()            | `const std::string &`                                              | Name of the test currently running (set by the runner before each test)                                                                                                                                      |
| send_message()            | function                                                           | Thread safe message output (stdout), supports std::format                                                                                                                                                    |
| send_error()              | function                                                           | Thread safe error output (stderr), supports std::format                                                                                                                                                      |
| message_mutex()           | `std::mutex &`                                                     | The message mutex used by the library for thread safe output, you can lock this if you have messages not comming through the message functions                                                               |
| test_warnings()           | `uint64_t &`                                                       | Per-thread warning count of the running test; `ASSERT_*` failures increment it (see ASSERT vs REQUIRE)                                                                                                       |
| Version                   | struct with static `major()` / `minor()` / `patch()` / `version()` | Library version; also available as the `PROBARE_VERSION`, `PROBARE_VERSION_MAJOR`, `PROBARE_VERSION_MINOR` and `PROBARE_VERSION_PATCH` macros                                                                |
| report_json()             | `std::string report_json(const TestSummary &)`                     | Serialize a summary as JSON (see Reports)                                                                                                                                                                    |
| report_markdown()         | `std::string report_markdown(const TestSummary &)`                 | Serialize a summary as Markdown                                                                                                                                                                              |
| format_duration()         | `std::string format_duration(std::chrono::nanoseconds)`            | Human readable duration string                                                                                                                                                                               |
| Failure                   | concept                                                            | Constraint on the failure types used by the check templates: a static `fail()` plus a formattable `fail(fmt, args...)`. `Warn` and `Error` satisfy it                                                        |
| Warn / Error              | structs with static `fail()` / `fail(fmt, args...)`                | Severity types used by the check templates: `Warn::fail()` counts a warning and continues, `Error::fail()` throws `TestFailure` to end the test. The message is optional: `fail()` can be called without one |

`TestSummary` holds one `TestResult` per selected test (`file`, `name`,
`duration`, `warnings` and a `TestStatus`: `NOT_RUN`, `PASSED`, `WARNED` or
`FAILED`; tests that never ran because of an interrupt stay `NOT_RUN`), the
total `duration`, and the atomic counters `success`, `warnings` and `error`.

## Entrypoint

Link against `probarepp_main` to use the ready made entrypoint, which runs all
registered tests and prints a summary (successes, warnings, errors and
duration). The entrypoint accepts command line flags:

```bash
probarepp_test [--list] [--help] [--serial] [--cores <n>] \
               [--filter <pattern>]... [--skip <pattern>]... \
               [--shard <index>] [--shards <count>] \
               [--report <markdown|json>] [--output <file>]
```

- `--list` – print every registered test, prefixed with `(P)` (parallel) or
  `(S)` (serial), and exit
- `--help` – print the usage summary and exit
- `--serial` – run every test serially (no threads)
- `--cores <n>` – cap the parallel run at `n` workers (default:
  `std::thread::hardware_concurrency()`)
- `--filter <pattern>` – only run tests whose name contains the substring
  (case-insensitive); repeatable
- `--skip <pattern>` – skip tests whose name contains the substring
  (case-insensitive); repeatable
- `--shard <index>` / `--shards <count>` – run only shard `index` of `count`
  shards of the suite (for parallel CI)
- `--report <markdown|json>` – write a summary report to a file;
  `--output <file>` picks the file (default: `report.json` / `report.md` in the
  current directory)

### Selecting tests

`--skip` patterns take priority over `--filter` patterns, and both are matched
as case-insensitive substrings against the test name. Sharding then splits the
selected tests by `test_index % shard_count == shard_index`. Sharding is
validated at parse time: `--shard` requires `--shards`, the shard count may not
exceed the number of registered tests, and the shard index may not reach the
shard count (argument errors exit with `BAD_ARGUMENT`).

### Reports

`--report json` writes the summary as JSON (`probare::report_json`).
`--report markdown` does it as markdown. Both functions are also callable
directly on a `TestSummary`.

```json
{
    "success": 3,
    "warnings": 1,
    "errors": 0,
    "duration_ns": 1250000,
    "results": [
        {
            "file": "tests/self_test.cpp",
            "name": "self_test_sample",
            "duration_ns": 42000,
            "warnings": 0,
            "status": "P"
        }
    ]
}
```

`status` is `P` (passed), `W` (warned) or `F` (failed).

The markdown report groups the results by file, lists each test with its status
(`PASS`, `WARN` or `FAIL`) and share of the total duration, splits parameterized
tests into `### test/provider` sections, and skips tests that never ran:

```markdown
# Test Report

| Tests | Passed | Warnings | Errors | Duration     |
| ----- | ------ | -------- | ------ | ------------ |
| 67    | 31     | 20       | 16     | 695μs 943ns |

## Files

| File               | Tests | Passed | Warnings | Errors | Duration        | % of total |
| ------------------ | ----- | ------ | -------- | ------ | --------------- | ---------- |
| assert_macros.cpp  | 21    | 4      | 17       | 0      | 496μs 951ns    | 71.4%      |
| loops.cpp          | 2     | 2      | 0        | 0      | 7μs 24ns       | 1.0%       |
| messages.cpp       | 2     | 2      | 0        | 0      | 7μs 133ns      | 1.0%       |
| parameterized.cpp  | 5     | 3      | 2        | 0      | 6μs 844ns      | 1.0%       |
| report.cpp         | 9     | 8      | 1        | 0      | 234μs 141ns    | 33.6%      |
| require_macros.cpp | 14    | 0      | 0        | 14     | 94μs 499ns     | 13.6%      |
| runner.cpp         | 2     | 0      | 0        | 2      | 9μs 318ns      | 1.3%       |
| select.cpp         | 7     | 7      | 0        | 0      | 1ms 56μs 976ns | 151.9%     |
| self_test.cpp      | 1     | 1      | 0        | 0      | 29μs 475ns     | 4.2%       |
| select_probe.cpp   | 4     | 4      | 0        | 0      | 100ns           | 0.0%       |

## assert_macros.cpp

| Test                                          | Status | Duration     | % of total | Warnings |
| --------------------------------------------- | ------ | ------------ | ---------- | -------- |
| assert_eq_failure_records_warning             | WARN   | 23μs 966ns  | 3.4%       | 1        |
| assert_failure_does_not_abort_test            | WARN   | 8μs 246ns   | 1.2%       | 1        |
| assert_false_failure_records_warning          | WARN   | 4μs 298ns   | 0.6%       | 1        |
| assert_float_eq_failure_records_warning       | WARN   | 8μs 556ns   | 1.2%       | 1        |
| assert_float_eq_non_finite_ieee_semantics     | WARN   | 19μs 276ns  | 2.8%       | 1        |
| assert_float_eq_respects_epsilon              | WARN   | 51μs 427ns  | 7.4%       | 1        |
| ... | ... | ... | ... | ... |

...

## parameterized.cpp

### param_pair_forwarded/param_pair_forwarded_cases

| Index | Status | Duration | % of total | Warnings |
| ----- | ------ | -------- | ---------- | -------- |
| 0     | PASS   | 341ns    | 0.0%       | 0        |
| 1     | PASS   | 351ns    | 0.1%       | 0        |
| 2     | PASS   | 80ns     | 0.0%       | 0        |

### param_zero_mismatch/param_zero_mismatch_cases

| Index | Status | Duration   | % of total | Warnings |
| ----- | ------ | ---------- | ---------- | -------- |
| 0     | WARN   | 2μs 305ns | 0.3%       | 1        |
| 1     | WARN   | 3μs 767ns | 0.5%       | 1        |

...
```

### Parallel

`probare::run_tests(summary, parallel)` takes a worker count. `0` runs every
test serially. Otherwise tests flagged with `TEST_SERIAL` run first serially,
then the remaining tests run in parallel across up to `parallel` workers (the
`--cores` default is `std::thread::hardware_concurrency()`).

```cpp
probare::TestSummary summary{};
probare::TestOptions options{};
options.filters  = {"slow"};
options.skips    = {"known_bad"};
options.shard_index = 0;
options.shard_count   = 4;      // run 1 of 4 shards
options.parallel_cores = 2;     // 0 forces serial
auto ok = probare::run_tests(summary, options);
```

### Exit codes

The entrypoint returns a `probare::ExitCode`: `OK` (all passed), `WARNINGS`
(warnings but no errors), `ERRORS`, `INTERRUPTED` (stopped before every selected
test ran), or a flag/argument error (`UNKNOWN_FLAG`, `BAD_ARGUMENT`).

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
