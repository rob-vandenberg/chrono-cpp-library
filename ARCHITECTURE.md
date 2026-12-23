# Architecture of Chrono Cpp Library

C++20 and Qt 6, built with CMake. One static library, `chrono-cpp-library`, with a folder per group under
`src/chrono/`:

| Folder | What it is |
|---|---|
| `sections_window/` (+ `pages/`) | A window with sections and pages; the Settings window, General, Regional Formats and Keyboard shortcuts pages |
| `dialog/` | CDialog, CDialogBox and CDialogWindow: every dialog box, and every window built on QDialog; CWindowBlocker, our own modal; the answer to a drop |
| `message_box/` | CMessageBox, of before CDialogBox |
| `about_box/` | CAboutBox |
| `icon_button/` | CIconButton |
| `look/` | The colour table and UI theme files, the theme painter, ScaledStyle (a proxy style around Fusion), UI scaling, fonts, window places |
| `popup_placement/` | Menus and lists open inside their window |
| `regional_formats/` | Dates, times, numbers and measurements |
| `program_restart/` | Starting the program again |
| `updates/` | The update check and the update's dialog boxes |
| `preview_panel/` | The preview panel beside a list |

Beside it: `translations/` (the library's texts), `art/` (icons and the built-in UI themes), `fonts/` (Noto Sans),
`example/` (a small program with a Settings window), `ui-theme-editor/` (the UI Theme Editor program and its test) and
`tests/` (one test per group). Every class and what it is built on: `docs/class-hierarchy.md`.
