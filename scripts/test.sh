#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}" && pwd)/.."

cd "$PROJECT_ROOT"

CONFIG="Debug"
KEYWORD="debug"

while [[ $# -gt 0 ]]; do
    case "$1" in
        release)
            CONFIG="Release"
            KEYWORD="release"
            shift
            ;;
        debug)
            CONFIG="Debug"
            KEYWORD="debug"
            shift
            ;;
        reldeb)
            CONFIG="RelWithDebInfo"
            KEYWORD="reldeb"
            shift
            ;;
        *)
            echo "Error: unknown config '$1' (expected debug, release or reldeb)" >&2
            exit 1
            ;;
    esac
done

echo "=== clang ==="
"$SCRIPT_DIR/configure.sh" clang
"$SCRIPT_DIR/build.sh" "$KEYWORD"

echo "=== gcc ==="
"$SCRIPT_DIR/configure.sh" gcc -B build_gcc
"$SCRIPT_DIR/build.sh" -B build_gcc "$KEYWORD"

echo "=== cc ==="
"$SCRIPT_DIR/configure.sh" cc -B build_cc
"$SCRIPT_DIR/build.sh" -B build_cc "$KEYWORD"

BIN_DIR="$PROJECT_ROOT/build/$CONFIG/bin"
SELFTEST="$BIN_DIR/probarepp_test"
DEMO="$BIN_DIR/probarepp_test_demo"
CUSTOM_FAILURE_DEMO="$BIN_DIR/probarepp_test_custom_failure"

PKG_TMP="$(mktemp -d)"
trap 'rm -rf "$PKG_TMP"' EXIT

if [[ ! -x "$SELFTEST" || ! -x "$DEMO" || ! -x "$CUSTOM_FAILURE_DEMO" ]]; then
    echo "Error: build missing executable in $BIN_DIR" >&2
    exit 1
fi

pass=0
fail=0

check() {
    # check "<desc>" <expected-exit> -- <command...>
    # The command's stdout/stderr is only shown when the check fails.
    local desc="$1" expected="$2"; shift 2
    [[ $1 == "--" ]] && shift
    local got out
    if out="$("$@" 2>&1)"; then
        got=0
    else
        got=$?
    fi
    if [[ "$got" == "$expected" ]]; then
        echo "PASS: $desc (exit $got)"
        pass=$((pass + 1))
    else
        echo "FAIL: $desc (expected exit $expected, got $got)"
        printf '%s\n' "$out"
        fail=$((fail + 1))
    fi
}

echo "=== probarepp_test ==="
check "self-test passes" 0 -- "$SELFTEST"
check "self-test serial passes" 0 -- "$SELFTEST" --serial

echo "=== probarepp_test_demo (probarepp_main entrypoint) ==="
check "demo passes" 0 -- "$DEMO"
check "demo --list exits OK" 0 -- "$DEMO" --list
check "demo --filter demo exits OK" 0 -- "$DEMO" --filter demo
check "demo --bogus rejected" 1 -- "$DEMO" --bogus
check "demo --filter (missing value) rejected" 2 -- "$DEMO" --filter
check "demo --shard 5 --shards 2 rejected" 2 -- "$DEMO" --shard 5 --shards 2
check "demo --shard without --shards rejected" 2 -- "$DEMO" --shard 1
check "demo --shard 0 with --shards 2 accepted" 0 -- "$DEMO" --shard 0 --shards 2
check "demo --shards exceeding test count rejected" 2 -- "$DEMO" --shards 99999
check "demo --report markdown --output out.md" 0 -- "$DEMO" --report markdown --output build/report/out.md
check "demo --report md --output out2.md" 0 -- "$DEMO" --report md --output build/report/out2.md
check "demo --report json --output out.json" 0 -- "$DEMO" --report json --output build/report/out.json

echo "=== probarepp_test_custom_failure (custom Failure types) ==="
check "custom-failure demo passes" 0 -- "$CUSTOM_FAILURE_DEMO"

echo "=== installed package (find_package round-trip) ==="
check "install to temp prefix" 0 -- \
    "$SCRIPT_DIR/install.sh" -p "$PKG_TMP/prefix" "$KEYWORD"

PKG_CMAKE_DIR=""
for candidate in "$PKG_TMP/prefix"/lib*/cmake/probarepp; do
    if [[ -d "$candidate" ]]; then
        PKG_CMAKE_DIR="$candidate"
        break
    fi
done

PKG_VERSION=""
if [[ -n "$PKG_CMAKE_DIR" && -f "$PKG_CMAKE_DIR/probareppConfigVersion.cmake" ]]; then
    PKG_VERSION="$(sed -n 's/^set(PACKAGE_VERSION "\([^"]*\)".*/\1/p' \
        "$PKG_CMAKE_DIR/probareppConfigVersion.cmake")"
fi

if [[ -z "$PKG_CMAKE_DIR" || -z "$PKG_VERSION" ]]; then
    echo "FAIL: installed package missing cmake dir or ConfigVersion" \
        "(dir='$PKG_CMAKE_DIR' version='$PKG_VERSION')"
    fail=$((fail + 1))
else
    # CMake silently ignores C sources in a CXX-only project, so the only
    # guard against re-adding C globbing is the module content itself.
    check "create_probare_test does not glob C sources" 1 -- \
        grep -q '\*\.c"' "$PKG_CMAKE_DIR/ProbareTest.cmake"

    check "consumer configure: versioned find_package, no module-path leak" 0 -- \
        cmake -S "$PROJECT_ROOT/projects/consumer" -B "$PKG_TMP/consumer" \
        -DCMAKE_PREFIX_PATH="$PKG_TMP/prefix" \
        -DPROBAREPP_REQ_VERSION="$PKG_VERSION"
    check "consumer builds" 0 -- \
        cmake --build "$PKG_TMP/consumer"
    check "consumer test binary passes" 0 -- \
        "$PKG_TMP/consumer/consumer_tests"
    check "find_package rejects a newer version" 1 -- \
        cmake -S "$PROJECT_ROOT/projects/consumer" -B "$PKG_TMP/consumer_bad" \
        -DCMAKE_PREFIX_PATH="$PKG_TMP/prefix" \
        -DPROBAREPP_REQ_VERSION=999.0

    # An explicit C++17 pin must warn, not silently upgrade (exit 0 + warning).
    pin_rc=0
    pin_out="$(cmake -S "$PROJECT_ROOT/projects/consumer" -B "$PKG_TMP/consumer17" \
        -DCMAKE_PREFIX_PATH="$PKG_TMP/prefix" \
        -DCMAKE_CXX_STANDARD=17 2>&1)" || pin_rc=$?
    # CMake wraps long messages across lines. Normalize whitespace before matching.
    pin_flat="$(printf '%s\n' "$pin_out" | tr -s '[:space:]' ' ')"
    if [[ $pin_rc -eq 0 && "$pin_flat" == *"will be raised to C++20"* ]]; then
        echo "PASS: C++17 pin warns instead of silent upgrade"
        pass=$((pass + 1))
    else
        echo "FAIL: C++17 pin (exit $pin_rc, warning not found)"
        printf '%s\n' "$pin_out"
        fail=$((fail + 1))
    fi
fi

echo
echo "Results: $pass passed, $fail failed"
[[ $fail -eq 0 ]]
