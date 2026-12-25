# Requirements of Chrono Cpp Library

1. The library holds the code every Chrono program shares, once: the Preferences window and its pages, the keyboard
   shortcuts, the dialog boxes and dialog windows, the blocking of the windows behind them, the answer to a drop, the About box, the look and the UI scaling, the placing of menus and dropdown lists,
   the regional formats, the restart, the update and the preview panel.
2. It is generic: nothing in it names a program that uses it, stands in that program's namespace, or includes that
   program's headers.
3. A program takes it with CMake FetchContent from a tag on GitHub, never from main.
4. README.md is the complete guide for a program that switches to it; `docs/` has a page per group.
5. Its texts are translated into the same 12 languages as the Chrono programs.
6. Every group has its own tests, which run offscreen.
7. The UI colour table: every colour on screen comes from a named role of the UI theme; nothing on screen is a colour
   Qt calculates. Dark, light, high-contrast dark and high-contrast light are built-in UI themes, kept as files. A colour that only one application has stands in UI theme
   files of that application, never in the code (D-077).
8. The UI Theme Editor shows a sample main window, a sample Preferences window and a sample About box, with every role on screen, and edits,
   loads and saves UI themes.
