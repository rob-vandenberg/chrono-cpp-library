#!/usr/bin/env bash
# Starts the Chrono C++ library's UI Theme Editor, and nothing else: it never builds. "--light" starts with the light UI theme.
cd "$(dirname "$0")" || exit 1
editor=./build/ui-theme-editor/chrono-ui-theme-editor
if [ ! -x "$editor" ]; then
    message="The UI Theme Editor has not been built yet."
    echo "$message" >&2
    # Started from the desktop, no terminal shows the line above.
    if command -v kdialog > /dev/null; then kdialog --error "$message"; fi
    exit 1
fi
exec "$editor" "$@"
