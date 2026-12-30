#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}" && pwd)/.."

cd "$PROJECT_ROOT"

BUILD_DIR="build"
BUILD_ARGS=()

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
        clean)
            BUILD_ARGS+=("--clean-first")
            shift
            ;;
        release)
            BUILD_ARGS+=("--config Release")
            shift
            ;;
        debug)
            BUILD_ARGS+=("--config Debug")
            shift
            ;;
        reldeb)
            BUILD_ARGS+=("--config RelWithDebInfo")
            shift
            ;;

        *)
            BUILD_ARGS+=("$1")
            shift
            ;;
    esac
done

cmake --build "$BUILD_DIR" "${BUILD_ARGS[@]}"
