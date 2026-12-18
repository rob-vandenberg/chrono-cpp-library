# The Chrono C++ library

The code every Chrono program shares: the Settings window and its pages, the keyboard shortcuts, the message box, the
About box, the look and the UI scaling, the placing of menus and dropdown lists, localization, the restart and the
update. C++20, Qt 6. Version 1.1.0 (`CMakeLists.txt`).

## What it holds

| Folder | What it is | Page |
|---|---|---|
| `src/chrono/sections_window/` | A window with a list of sections and their pages | [sections window](docs/sections-window.md) |
| `src/chrono/sections_window/` + `pages/` | The Settings window, General and Localization pages | [settings window](docs/settings-window.md) |
| `src/chrono/sections_window/pages/` | Keyboard shortcuts, with key pairs | [keyboard shortcuts](docs/keyboard-shortcuts.md) |
| `src/chrono/message_box/` | CMessageBox | [message box](docs/message-box.md) |
| `src/chrono/about_box/` | CAboutBox | [about box](docs/about-box.md) |
| `src/chrono/look/` | The 51 window colours, their painting, UI scaling, exact font sizes | [look and scaling](docs/look-and-scaling.md) |
| `src/chrono/popup_placement/` | Menus and lists open inside their window | [pop-up placement](docs/popup-placement.md) |
| `src/chrono/localization/` | How dates, times, numbers and measurements are written | [localization](docs/localization.md) |
| `src/chrono/program_restart/` | Starting the program again | [restart](docs/restart.md) |
| `src/chrono/updates/` | The update check, the update window and Check for updates | [updates](docs/updates.md) |

`art/` holds the library's own icons, `fonts/` the Noto Sans fonts (SIL Open Font License, `fonts/OFL.txt`),
`example/` a small program with a Settings window, `tests/` the tests.

## The CMake lines

A program takes the library from its repository at a tagged version, so one clone of the program is enough to build
it; CMake downloads the archive itself, without git. Where the library's own folder stands beside the program's
folder, that folder is used instead:

```cmake
include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)  # the files of the archive get the time of the download
endif()
FetchContent_Declare(chrono_cpp_library
    URL https://github.com/rob-vandenberg/chrono-cpp-library/archive/refs/tags/1.0.0.tar.gz
    URL_HASH SHA256=7a0326601153cd23c46a26a3efedaacb7eeb00e3eb312814483c0bd362d00691)
if(NOT DEFINED FETCHCONTENT_SOURCE_DIR_CHRONO_CPP_LIBRARY AND EXISTS "${CMAKE_SOURCE_DIR}/../chrono-cpp-library/CMakeLists.txt")
    set(FETCHCONTENT_SOURCE_DIR_CHRONO_CPP_LIBRARY "${CMAKE_SOURCE_DIR}/../chrono-cpp-library")
endif()
FetchContent_MakeAvailable(chrono_cpp_library)
target_link_libraries(my_program PRIVATE chrono_cpp)
```

The hash is that of the tag's archive: `curl -sL <the URL> | sha256sum`. A new tag needs both lines changed.

The target `chrono_cpp` brings its include folder (`#include "chrono/look/theme.h"`), Qt Widgets, Svg, Network and
Concurrent (DBus on Linux), its icons and its fonts. The library's own tests and example are built only when the
library is built on its own:

```bash
cmake -S . -B build -G Ninja && cmake --build build && ctest --test-dir build
```

## What a program must provide

Very little. After the `QApplication` is made, and before the first window:

```cpp
QApplication::setStyle(new chrono::ScaledStyle(QStyleFactory::create("Fusion")));
chrono::useLibraryLook();
```

`useLibraryLook()` sets the program font (Noto Sans 10 pt), gives the windows and the message box the library's
scaling, frame colour, icons and window place, and installs the pop-up placement. Then a program gives each window
what is its own: a `QSettings` to keep things in, and for the General and Keyboard shortcuts pages a small class with
its languages, theme and commands (`CGeneralProgram`, `CShortcutProgram`; see `example/main.cpp`).

Icons: the library asks for icons by name (`ok`, `cancel`, `message-warning`, ...). A program's own
`:/art/icons-dark/<name>.svg` and `:/art/icons-light/<name>.svg` win; where it has none, the library's own are used.

## -nograb (every Qt program)

On X11, Qt grabs the keyboard and mouse of the whole desktop while a menu, dropdown list or pop-up is open; then no
other program and no desktop shortcut gets a key. The library's pop-ups are no exception, so every program gives Qt
the switch `-nograb` at every start: `main()` adds it to the arguments it passes to `QApplication`, and reads its own
files and options from its original arguments (Qt on Wayland leaves the switch in). `example/main.cpp` shows it.

## Rules of the library

1. It has a version of its own, in one place: the `project(chrono-cpp-library VERSION x.y.z)` line of `CMakeLists.txt`.
2. Every C++ and CMake file shows its own version and version history right after its `#include` lines (or its
   `project()` line), newest entry first.
3. Nothing in it names a program that uses it, stands in that program's namespace, or includes that program's headers.
   The look is in namespace `chrono`; the C-classes stand in no namespace.
4. For now only Chrono Text's coding chat changes it.
5. Its tests run offscreen with `ctest` and pass before every commit.
6. Its repository is https://github.com/rob-vandenberg/chrono-cpp-library; a program builds from a tag, never from main.
