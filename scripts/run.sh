#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}" && pwd)/.."

cd "$PROJECT_ROOT"

BUILD_DIR="build"
EXECUTABLE="probarepp_test"
PROGRAM_ARGS=()

LIST_PROGRAMS=false
BUILD_FIRST=false

BUILD_DIR_TYPE="Debug"

while [[ $# -gt 0 ]]; do
    case "$1" in
        -B)
            BUILD_DIR="${2:-}"
            if [[ -z "$BUILD_DIR" ]]; then
                echo "Error: -B requires a build directory" >&2
                exit 1
            fi
            shift 2
            ;;

        -t)
            EXECUTABLE="${2:-}"
            if [[ -z "$EXECUTABLE" ]]; then
                echo "Error: -t requires a executable target" >&2
                exit 1
            fi
            shift 2
            ;;

        list)
            LIST_PROGRAMS=true
            shift
            ;;

        build)
            BUILD_FIRST=true
            shift
            ;;


        # build type, e.g. search dir for programs
        dist)
            BUILD_DIR_TYPE="dist"
            shift
            ;;
        release)
            BUILD_DIR_TYPE="Release"
            shift
            ;;
        debug)
            BUILD_DIR_TYPE="Debug"
            shift
            ;;
        reldeb)
            BUILD_DIR_TYPE="RelWithDebInfo"
            shift
            ;;

        --)
            shift
            PROGRAM_ARGS+=("$@")
            break
            ;;
        *)
            PROGRAM_ARGS+=("$1")
            shift
            ;;
    esac
done

if $BUILD_FIRST; then
    case "$BUILD_DIR_TYPE" in
        Release)
            "$SCRIPT_DIR/build.sh" -B "$BUILD_DIR" release
            ;;
        Debug)
            "$SCRIPT_DIR/build.sh" -B "$BUILD_DIR" debug
            ;;
        RelWithDebInfo)
            "$SCRIPT_DIR/build.sh" -B "$BUILD_DIR" reldeb
            ;;
        dist)
            "$SCRIPT_DIR/build.sh" -B "$BUILD_DIR"
            ;;
    esac
fi

BIN_DIR="$BUILD_DIR/$BUILD_DIR_TYPE/bin"

if [[ ! -x "$BIN_DIR" ]]; then
    echo "Error: binary directory does not exist: $BIN_DIR" >&2
    exit 1
fi

if $LIST_PROGRAMS; then
    echo "====================================[ List ]===================================="
    ls "$BIN_DIR"
    exit
fi


cd "$BIN_DIR"

if [[ ! -x "$EXECUTABLE" ]]; then
    echo "Error: executable not found: $EXECUTABLE" >&2
    exit 1
fi

exec "./$EXECUTABLE" "${PROGRAM_ARGS[@]}"
