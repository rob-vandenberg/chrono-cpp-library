# AGENTS.md: guide for AI agents and contributors

**`REQUIREMENTS.md` is the brief. Read it before anything else.**

## 1. Orientation

README.md is the guide for a program that uses the library; `docs/` has a page per group; `ARCHITECTURE.md` gives the
layout; `DECISIONS.md` lists the owner's decisions.

## 2. Naming

| Context | Form |
|---|---|
| Project name, user-facing text | **Chrono Cpp Library** |
| Project identifier, repository name | `chrono-cpp-library` |
| Where a name must be one word | `chrono_cpp_library` |

## 3. Technology

C++20, Qt 6 (Core, Gui, Widgets, Svg, Network, Concurrent, on Linux DBus, and Test), CMake with Ninja. Build and test:

```bash
cmake -S . -B build -G Ninja && cmake --build build && QT_QPA_PLATFORM=offscreen ctest --test-dir build
```

The UI Theme Editor's test runs on an offscreen screen of 1920x1080: from `build/ui-theme-editor`,
`QT_QPA_PLATFORM="offscreen:configfile=../../ui-theme-editor/offscreen-screen.json" ./test_ui_theme_editor`.

## 4. Golden rules

The rules of the library are in README.md, "Rules of the library".

## 5. Code conventions

Every C++ and CMake file shows its own version and version history right after its `#include` lines (or its
`project()` line), newest entry first. The look is in namespace `chrono`; the C-classes stand in no namespace.
