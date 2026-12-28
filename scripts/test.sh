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

"$SCRIPT_DIR/configure.sh"
"$SCRIPT_DIR/build.sh" "$KEYWORD"

BIN_DIR="$PROJECT_ROOT/build/$CONFIG/bin"
SELFTEST="$BIN_DIR/probarepp_test"
DEMO="$BIN_DIR/probarepp_test_demo"
CUSTOM_FAILURE_DEMO="$BIN_DIR/probarepp_test_custom_failure"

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

echo "=== probarepp_test_demo (probarepp_main entrypoint) ==="
check "demo passes" 0 -- "$DEMO"
check "demo --list exits OK" 0 -- "$DEMO" --list
check "demo --filter demo exits OK" 0 -- "$DEMO" --filter demo
check "demo --bogus rejected" 1 -- "$DEMO" --bogus
check "demo --filter (missing value) rejected" 1 -- "$DEMO" --filter
check "demo --shard 5 --shards 2 rejected" 2 -- "$DEMO" --shard 5 --shards 2

echo "=== probarepp_test_custom_failure (custom Failure types) ==="
check "custom-failure demo passes" 0 -- "$CUSTOM_FAILURE_DEMO"

echo
echo "Results: $pass passed, $fail failed"
[[ $fail -eq 0 ]]
