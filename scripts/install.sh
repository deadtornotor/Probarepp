#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}" && pwd)/.."

cd "$PROJECT_ROOT"

BUILD_DIR="build"
PREFIX=""
INSTALL_ARGS=()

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

        -p|--prefix)
            PREFIX="${2:-}"
            if [[ -z "$PREFIX" ]]; then
                echo "Error: -p requires a prefix path" >&2
                exit 1
            fi
            shift 2
            ;;

        release)
            INSTALL_ARGS+=("--config Release")
            shift
            ;;
        debug)
            INSTALL_ARGS+=("--config Debug")
            shift
            ;;
        reldeb)
            INSTALL_ARGS+=("--config RelWithDebInfo")
            shift
            ;;

        *)
            if [[ -n "$PREFIX" ]]; then
                echo "Error: prefix already set; unexpected argument: $1" >&2
                exit 1
            fi
            PREFIX="$1"
            shift
            ;;
    esac
done

if [[ -z "$PREFIX" ]]; then
    echo "Error: a prefix path is required (pass it as a positional argument or with -p)" >&2
    exit 1
fi

cmake --install "$BUILD_DIR" --prefix "$PREFIX" "${INSTALL_ARGS[@]}"