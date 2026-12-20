#!/usr/bin/env bash
# Builds the Chrono C++ library's UI Theme Editor if needed, and starts it. "--light" starts with the light UI theme.
# A build that fails shows its output; the program's own messages reach the terminal.
set -e
cd "$(dirname "$0")"
if ! output=$(cmake -S . -B build -G Ninja 2>&1 && cmake --build build 2>&1); then
    printf '%s\n' "$output" >&2
    echo "The UI Theme Editor could not be built." >&2
    exit 1
fi
exec ./build/ui-theme-editor/chrono-ui-theme-editor "$@"
