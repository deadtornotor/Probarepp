#!/usr/bin/env bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

export PATH="${SCRIPT_DIR}:$PATH"

cd "$PROJECT_ROOT" || exit 1


echo "Entered development shell in $PROJECT_ROOT"
echo "Press Ctrl-D or type 'exit' to leave."

bash
