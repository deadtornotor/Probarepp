#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}" && pwd)/.."

cd "$PROJECT_ROOT"

#git submodule update --init --recursive

BUILD_DIR="build"
CMAKE_ARGS=()
SANITIZERS=()
CLEAN=false

GENERATOR="Ninja Multi-Config"

export CC="clang"
export CXX="clang++"

while [[ $# -gt 0 ]]; do
    case "$1" in
        clean)
            CLEAN=true
            shift
            ;;

        -B)
            BUILD_DIR="${2:-}"
            if [[ -z "$BUILD_DIR" ]]; then
                echo "Error: -B requires a build directory" >&2
                exit 1
            fi
            shift 2
            ;;

        -G)
            GENERATOR="${2:-}"
            if [[ -z "$GENERATOR" ]]; then
                echo "Error: -G requires a build file generator" >&2
                exit 1
            fi
            shift 2
            ;;

        # Compilers
        clang)
            CLEAN=true
            export CC="clang"
            export CXX="clang++"
            shift
            ;;
        gcc)
            CLEAN=true
            export CC="gcc"
            export CXX="g++"
            shift
            ;;
        cc)
            CLEAN=true
            export CC="cc"
            export CXX="c++"
            shift
            ;;

        # Sanitizers
        asan)
            SANITIZERS+=(address)
            shift
            ;;
        tsan)
            SANITIZERS+=(thread)
            shift
            ;;
        ubsan)
            SANITIZERS+=(undefined)
            shift
            ;;

        *)
            CMAKE_ARGS+=("$1")
            shift
            ;;
    esac
done

if $CLEAN; then
    echo "Cleaning build dir"
    if [[ -d "$BUILD_DIR" ]]; then
        rm "$BUILD_DIR" -r
    fi
fi

if ((${#SANITIZERS[@]})); then
    SAN_FLAGS="$(IFS=,; echo "${SANITIZERS[*]}")"

    CMAKE_ARGS+=(
        "-DPROBAREPP_SANITIZER=${SAN_FLAGS}"
    )
fi

cmake -G "$GENERATOR" -S "$PROJECT_ROOT" -B "$BUILD_DIR" "${CMAKE_ARGS[@]}"
