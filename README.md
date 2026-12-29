# The Chrono C++ library

The code every Chrono program shares: the Preferences window and its pages, the keyboard shortcuts, the dialog boxes and
dialog windows with their own modal, the answer to a drop, the About box, the look and the UI scaling, the placing of menus and dropdown lists, the
regional formats, the preview panel, the restart and the update. C++20, Qt 6. The version is in `CMakeLists.txt`.

**For the coding chat of a Chrono program that has its own copies of this code:** this page and the pages in `docs/`
are all you need to switch your program to the library. Read them, find your program's own copy of each group (the
table below says what to look for), and then offer the owner a changelist for the switch, in the order of
[Switching a program to the library](#switching-a-program-to-the-library).

## What it holds

Regional Formats is the new name of what used to be called Localization: how dates, times, numbers, currency, measurements and temperatures are written. A program's own Localization section is this group.

| Folder | What it is | Page |
|---|---|---|
| `src/chrono/sections_window/` | A window with a list of sections and their pages | [sections window](docs/sections-window.md) |
| `src/chrono/sections_window/` + `pages/` | The Preferences window, General and Regional Formats pages | [Preferences window](docs/preferences-window.md) |
| `src/chrono/sections_window/pages/` | Keyboard shortcuts, with key pairs | [keyboard shortcuts](docs/keyboard-shortcuts.md) |
| `src/chrono/dialog/` | CDialogBox, CDialogWindow and CWindowBlocker, our own modal | [dialog box](docs/dialog-box.md), [dialog window](docs/dialog-window.md), [window blocker](docs/window-blocker.md) |
| `src/chrono/drag_and_drop/` | The answer to a drop, for what goes from one instance of a program to another | [drag and drop](docs/drag-and-drop.md) |
| `src/chrono/message_box/` | CMessageBox, for programs that have it | [message box](docs/message-box.md) |
| `src/chrono/about_box/` | CAboutBox | [about box](docs/about-box.md) |
| `src/chrono/icon_button/` | CIconButton | [icon button](docs/icon-button.md) |
| `src/chrono/look/` | The colour table and per-window colours, their painting, UI scaling, exact font sizes, window places, Alt underlines | [look and scaling](docs/look-and-scaling.md) |
| `src/chrono/popup_placement/` | Menus and lists open inside their window | [pop-up placement](docs/popup-placement.md) |
| `src/chrono/regional_formats/` | Regional Formats: how dates, times, numbers and measurements are written | [regional formats](docs/regional-formats.md) |
| `src/chrono/program_restart/` | Starting the program again | [restart](docs/restart.md) |
| `src/chrono/updates/` | The update check, the update's dialog boxes and Check for updates | [updates](docs/updates.md) |
| `translations/` | The library's texts in 13 languages, for Poedit | [translations](docs/translations.md) |
| `src/chrono/preview_panel/` | The preview panel beside a list: its splitter bar and its handle bar in the window's margin | [preview panel](docs/preview-panel.md) |
| `ui-theme-editor/` + `src/ui-themes/` | The UI Theme Editor, and the built-in dark and light UI themes as files | [UI Theme Editor](docs/ui-theme-editor.md) |

Every class of the library and what it is built on: [class hierarchy](docs/class-hierarchy.md).

`art/` holds the library's own icons, `fonts/` the Noto Sans fonts (SIL Open Font License, `fonts/OFL.txt`),
`example/` a small program with a Preferences window, `tests/` the tests: each group has its own.

## What each group replaces, and what the program gives it

Look in your program for the code in the second column: the class and file names are the usual ones in Chrono
programs, and what the user sees tells you where it is when the names differ.

| Group | Your own copy: what to look for | What your program gives it |
|---|---|---|
| Preferences window | A preferences or settings dialog with a list of sections on the left and pages on the right, OK, Apply, Cancel, Restore Defaults, Import and Export (`settings_window`, `preferences_dialog`, `SettingsDialog`, `settings_pages/`) | A `QSettings`, the window's title, its first and smallest size at 100%; each own page as a `CSettingsSection` |
| General page | The page with language, theme, UI scaling and factory reset | A `CGeneralProgram`: its languages, theme, scaling, `save`, the factory reset text and action; `updater()` for Check for updates, `customTheme()` for the colours of Custom |
| Import and export | The items Import and Export of the File menu, their windows, and the code that reads and writes their files | A `CImportExport` with a `CWindowParts` ([import and export](docs/import-and-export.md)); nothing when the program has only Preferences |
| Regional Formats page | A Localization (or Regional Formats) page: short and long date, time, number, first day, measurement and temperature formats | The groups it shows (`CRegionalFormatsSection::Shown`), the `QSettings`, a `use` function |
| Keyboard shortcuts | A shortcuts page or window with Add and Remove per command, a "key in use" question, key pairs (Ctrl+K, Ctrl+C) | A `CShortcutProgram`: its commands (id, group, name), their keys and default keys, `setKeys`, `saveKeys`; optional reserved keys |
| Dialog box | Uses of `QMessageBox`, or an own message window with icon, text and buttons | Nothing: `useLibraryLook()` gives it the scaling and icons. `CMessageBox`, from before it, is only for a program that has it already |
| Dialog window | A `QDialog` of its own, with fields or beside the main window; `exec()`, `setModal()` | The contents as a layout, the buttons and a first size (`CDialogWindow`); a dialog of Qt goes through `CWindowBlocker::ask()` |
| Answer to a drop | Something of its own that is dragged between instances, such as a tab | A `CDropSender` on the drag, and `chrono::drop_answer` in the window that receives |
| About box | An About dialog with icon, name, version, copyright, link, license and Check for Update | `CAboutBox::Program`: display name, version, first release year, repository URL, icon, license file |
| Look and scaling | A theme or palette file with the window colours, a scaling setting (50 to 200%), a proxy style, font-size code, window size and place kept in settings, Alt underlines | The scaling in percent (`setProgramScale`) and the theme (`useTheme`); its own icons in `:/art/icons-dark/` and `:/art/icons-light/` |
| Pop-up placement | An event filter that moves menus and dropdown lists inside the window | Nothing: `useLibraryLook()` installs it |
| Restart | Code that starts the program again after a language change, a factory reset or an update | The files to delete first; `CProgramRestart::run()` last in `main()` |
| Updates | An update check against GitHub's releases, an update window, a download and install through PackageKit | `CUpdater::Program`: display name, GitHub repository (`owner/name`), version; a `QSettings` |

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
    URL https://github.com/rob-vandenberg/chrono-cpp-library/archive/refs/tags/7.0.83.tar.gz
    URL_HASH SHA256=db5b3bfeae6914b37476ada0ed50930b3fbba1a4603957092216456ae7a7f139)
if(NOT DEFINED FETCHCONTENT_SOURCE_DIR_CHRONO_CPP_LIBRARY AND EXISTS "${CMAKE_SOURCE_DIR}/../chrono-cpp-library/CMakeLists.txt")
    set(FETCHCONTENT_SOURCE_DIR_CHRONO_CPP_LIBRARY "${CMAKE_SOURCE_DIR}/../chrono-cpp-library")
endif()
FetchContent_MakeAvailable(chrono_cpp_library)
target_link_libraries(my_program PRIVATE chrono_cpp)
```

Use the newest tag (https://github.com/rob-vandenberg/chrono-cpp-library/tags). The lines above name 7.0.83, the
newest tag whose hash was known when this page was written: a version's own README cannot hold the hash of its own
archive, because the hash covers the README. The hash is that of the tag's archive, for example for 7.0.83:

```bash
curl -sL https://github.com/rob-vandenberg/chrono-cpp-library/archive/refs/tags/7.0.83.tar.gz | sha256sum
```

A new tag needs both the `URL` and the `URL_HASH` line changed. The second part, the local-folder override, makes a
build on the owner's computer use the library folder beside the program's folder, so a change of the library can be
tried in the program before it is tagged; the program's `build.sh` needs no change for any of this.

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

`useLibraryLook()` sets the program font (Noto Sans 10 pt), gives the windows and the dialog boxes the library's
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

## Switching a program to the library

The changelist for the switch has these items, in this order. Each one names the files of your program it touches.

1. **CMake.** Add the FetchContent lines of [The CMake lines](#the-cmake-lines) to the program's top-level
   `CMakeLists.txt`, with the newest tag and its hash, the local-folder override included, and link the program's
   target (and its test targets) to `chrono_cpp`. Remove from the program's CMake lists the source files of every
   own copy that the library replaces (item 3).
2. **`main()`.** After the `QApplication` is made, in this order: `QApplication::setStyle(new
   chrono::ScaledStyle(QStyleFactory::create("Fusion")))`, `chrono::useLibraryLook()`, and
   `chrono::UnderlinedLetters::follow()` if the program shows Alt underlines; then the scaling and theme the user
   chose (`chrono::setProgramScale`, `chrono::useTheme`). Qt gets `-nograb` ([-nograb](#-nograb-every-qt-program)).
   `chrono::useTheme(theme)` shows a theme: the colour table of the program's style, the palette, and the colour of
   the menus and dropdown lists, always together. Call it wherever the program shows a theme: at the start, when the
   user chooses another one, and, with System, when the desktop switches between light and dark
   (`QStyleHints::colorSchemeChanged`). The example in `example/main.cpp` shows how.
   Last in `main()`, after `QApplication::exec()`, `CProgramRestart::run()` ([restart](docs/restart.md)).
3. **Each own copy, group by group**, in this order, because the later groups build on the earlier ones: look and
   scaling, dialog box, pop-up placement, restart, About box, regional formats, the Preferences window with its General
   page, keyboard shortcuts, updates. For each group: include the library's header (`#include
   "chrono/<folder>/<file>.h"`), make the program's calls the library's (the group's page in `docs/` shows them),
   give the group what the table above says, and delete the program's own files of that group. The program's own
   Settings pages become `CSettingsSection`s ([Preferences window](docs/preferences-window.md)); its commands become a
   `CShortcutProgram` ([keyboard shortcuts](docs/keyboard-shortcuts.md)).
4. **The users' settings keep working.** A user who updates keeps every setting. The library writes only these keys
   in the `QSettings` the program hands in; everything else stays where the program keeps it:
   1. A window's size and place: `<key>-size` (at 100%), `<key>-position` and `<key>-maximized`, where `<key>` is
      the key the program gives the window. Where the program kept a window as Qt's geometry under another key,
      `chrono::takeOverGeometry(window, settings, oldKey, key)` takes it over once and removes the old one.
   2. Regional formats: the keys under `regional-formats/` (`date-order`, `date-separator`, `24-hour-clock`,
      `decimal-separator`, `thousands-separator`, `first-day`, `metric`, `temperature`, `currency`, `currency-before`,
      `currency-space`, and one `...-follow(s)-system` per group). Keys under `localization/`, the group's old name,
      the library takes over by itself ([regional formats](docs/regional-formats.md)). Where the program kept them
      under other names, it copies them to these names once, at the first start after the switch, and removes the
      old ones.
   3. Updates: `update/how_often_to_check`, `update/when_the_last_check_was_answered` and `update/the_skipped_version`;
      the same copy once where the program had its own names.
   4. The General values, the keyboard shortcuts and the program's own pages are read and written by the program
      itself (`CGeneralProgram`, `CShortcutProgram`, `CSettingsSection::save`), so their keys and files stay as they
      are. Export and Import write and read one file for the whole program ([import and export](docs/import-and-export.md)).
5. **Translations.** The library's texts are in `tr()` of their own classes (`CDialogBox`, `CAboutBox`,
   `CPreferencesWindow`, ...), and the library ships them translated in 13 languages (US English in the code, and da, de,
   en_GB, es, fr, it, nl, nb, pt_PT, fi, sv and ja in `translations/chrono-cpp-library_<language>.po`), as Qt ships
   `qtbase_<language>` for its own dialogs ([translations](docs/translations.md)). The program carries the library's
   catalog, loads it beside its own with a `QTranslator` at the start and at every change of language, and drops the
   library's texts from its own catalog: its `lupdate` no longer reads `${chrono_cpp_library_SOURCE_DIR}/src`.
   1. **The program's language.** The names of days and months in Regional Formats follow the program's language,
      never the computer's: the program calls `CRegionalFormats::setProgramLanguage(code)` at the start and at every
      change of language, before its texts are translated again ([regional formats](docs/regional-formats.md)).
6. **Packaging.** The update reaches GitHub over HTTPS, so the package carries Qt's TLS plugins and requires the
   certificates and OpenSSL ([updates](docs/updates.md) has the same lines):
   1. `packaging/builder/build_in_container.sh`, beside the other `copy_plugins` lines:
      `copy_plugins tls '*.so'`
   2. `packaging/nfpm.yaml`, the `.deb`'s `depends`: `- ca-certificates` and `- libssl3 | libssl3t64`
   3. `packaging/nfpm.yaml`, the `.rpm`'s `depends`: `- ca-certificates` and `- libssl.so.3()(64bit)`
   4. The library builds the Noto Sans fonts into the program, under the SIL Open Font License, so the package
      carries that licence. In `packaging/builder/build_in_container.sh`, beside the other `licence` lines, for a
      builder that builds into `/work/build` (CMake puts the library's files in `_deps/chrono_cpp_library-src` of the
      build folder): `licence noto-fonts /work/build/_deps/chrono_cpp_library-src/fonts/OFL.txt`
7. **Tests.** The library tests every group itself. Remove the program's tests of its own copies where they test
   only what the library now does; keep, and point at the library's classes, the tests of the program's own use:
   its pages, its commands and their keys, its menus and its settings keys. Every Qt program keeps its test that Qt
   gets `-nograb`.
8. **Documents.** The program's documents that describe a replaced copy (its `README.md`, requirements, design
   notes, `HANDOVER.md`) say that the group now comes from the Chrono C++ library, with the library's version.
9. **Version.** A switch is a step of the program's roadmap: y goes up, and z keeps counting (from 2.3.41 to
   2.4.42), in the program's own `project()` line, with a history line in every file that changed.

`example/main.cpp` is a complete program that uses the Preferences window with the General, Regional Formats and Keyboard
shortcuts pages: when a step is unclear, it shows how the parts fit together. Regional Formats shows every group, the
currency and the long date. Its Language list has the 13 languages of the Chrono programs (da, de, en_GB, en_US, es,
fr, it, nl, nb, pt_PT, fi, sv, ja), each named in its own language; a choice is shown at once in every window (the
library's translation, and the names of days and months) and kept for the next start.

## Moving to library 7.1.114 (the kept place, and French digits)

1. Nothing has to change. A window opens where it was left, also when the computer was busy when it opened. `chrono::frameAround()` asks the window itself.
2. `CKeyPairs::waysToWrite()` gives Ctrl+1 before Ctrl+Shift+1 for a digit that needs Shift. A program that corrects kept keys leaves such a digit as it is when its press belongs to another command.

## Moving to library 7.1.113 (shortcuts with Shift and a sign)

1. A key pressed with Shift and a sign is given to the program as its key: `Ctrl+Shift+8`, no longer `Ctrl+Shift+*`, which Qt never ran (D-095). A test that presses signs hands in a keyboard with `CKeyboardLayout::useForTests()`, because without a screen there is none.
2. A program corrects keys that it kept in the old form with `CKeyPairs::corrected()` when it reads them. On Wayland the keyboard is known only when the first window gets it: read them again in `CKeyboardLayout::whenKnown()`.
3. `CShortcutProgram::isSameKey()` now knows two ways to write one press. A program with a table of its own for that removes it.
4. Building the library needs the private headers of Qt's Gui module (on Ubuntu the package `qt6-base-private-dev`), for the key under a sign.

## Moving to library 7.1.112 (languages of the user in the import and the export)

1. Nothing has to change for a program without them. A program where the user defines languages gives and takes `FilePart::UserLanguages` in its `CProgramParts`, with `ExportFile::setUserLanguages()` and `userLanguages()` (D-094).
2. A program that recognizes such a file of another program gives a `CFoundFile` of the kind `OtherLanguages` with its `program`.

## Moving to library 7.1.111 (the titles of the windows for files)

1. The windows where files are chosen are called "Import from..." and "Export to..." (D-093): only a test that looks for the former titles changes.

## Moving to library 7.1.110 (the program that shortcuts are of)

1. A program that gives a `CFoundFile` of the kind `OtherShortcuts` also sets its `program`, as with `OtherTheme`: the dialog says "This file has the keyboard shortcuts of ..." (D-092).

## Moving to library 7.1.109 (shortcut files that come with a program)

1. The import from the window Keyboard Shortcuts always shows its dialog (D-091): a test that imports shortcuts there answers it.
2. A program that brings files with shortcuts calls `setShortcutFilesFolder()` ([import and export](docs/import-and-export.md)).
3. A program that gives a `CFoundFile` of the kind `OtherTheme` also sets its `program`, the name that the dialog shows.

## Moving to library 7.1.108 (a fixed smallest size)
Nothing has to change for the two windows themselves. The smallest size a program gives `CPreferencesWindow` and `CShortcutsWindow` is now the smallest size in every language (D-090). Before, the window became wider where a page or the buttons needed it: look whether the buttons fit at that size in every language of the program. A window of your own on `CSettingsWindow` drops its `smallestPageHeight()` and `smallestContent()`.

## Moving to library 7.1.107 (the import names its file)

Nothing has to change. The title of the import dialog is "Import - " and the name of the file (D-089): a test that compares the title follows it.

## Moving to library 7.1.105 (Activate theme after import)

Nothing has to change. The import from the File menu asks whether the themes are in use afterwards (D-087, [import and export](docs/import-and-export.md)). A program with editor themes gives its
`CProgramParts` `activate()` and looks at `CChosenParts::themes`.

## Moving to library 7.1.104 (Preview in the import)
Nothing has to change. Import from the File menu can show the UI theme of a file before it is imported (D-086, [import and export](docs/import-and-export.md)). A program with editor themes gives its
`CProgramParts` `canPreview()` and `preview()` to show those too.

## Moving to library 7.1.103 (one import and one export)

The interface of the library changes in these places (D-085, [import and export](docs/import-and-export.md)):

1. `CGeneralProgram::customTheme()` must be there: it returns the program's one `CCustomUiTheme(file, programName)`. `CustomTheme`, `isCustomThemeNew()` and `putBackCustomTheme()` are gone. `setTheme(Theme::Custom)` shows
   the colours again each time, and `save()` doesn't keep Custom while `customTheme().isNew()`: its colours could not be kept then.
2. A program with more than a window Preferences makes one `CImportExport`, gives it to each window with `setImportExport()`, and calls it from its File menu. Its windows no longer have `setFileDialogs()`, `setFileReader()`,
   `setImportDialogSetup()`, `setMayImport()`, `exportSettingsOver()`, `proposedFileName()`, `lastFolder()` and `keepFolder()`; what they did is in `CImportExport` and `CProgramParts`.
3. `CShortcutsWindow::OwnFile` has `exported` in the place of `parts`, and its `read` gets the part of the file in the place of a path. `fileParts()` is `exported()`.
4. `CSettingsFile` only turns settings into a part of a file and back; `ExportFile` reads and writes the file, also those of older versions.
5. New for a program's own use: `CSaveFileDialog::setQuestion()`, `uiThemeIn()`, and the themes for VS Code in `src/chrono/vs_code_themes/`.

## Moving to library 7.1.102 (high contrast and Custom)

1. The page General shows High-contrast light and High-contrast dark by itself (D-084). Where the program turns the theme of the page into `chrono::Theme`, it adds `HighContrastLight` and `HighContrastDark`, and `Custom` when it can
   import colours. A theme of the program's own for dark and light asks `chrono::isDark(theme)`.
2. A program with colours of its own can give two more UI theme files for high contrast: `chrono::useApplicationColours(darkPath, lightPath, highContrastDarkPath, highContrastLightPath)`.

## Moving to library 7.0.89 (the place of an application's UI theme files)

1. An application with colours of its own keeps its two UI theme files in one fixed place below its root folder: `src/ui-themes/ui-theme-dark.json` and
   `src/ui-themes/ui-theme-light.json`. The UI Theme Editor opens them with File > Load application theme..., and searches nowhere else (D-082).
   How the application uses them: `chrono::useApplicationColours()` ([how](docs/look-and-scaling.md)).

## Moving to library 7.0.88 (one tick box for both dates)

1. On the page Regional Formats one "Follow the system" holds for the short and the long date (D-081). `followSystem(Group::LongDate)` is null, and
   `CRegionalFormats::setFollowsSystem()` with Date or LongDate holds for both. Nobody loses a format of his own.

## Moving to library 7.0.85 (Preferences)

1. The window with the settings has the title "<Program> - Preferences", the one with the shortcuts "<Program> - Keyboard Shortcuts" (D-079). The program names its
   menu command "Preferences...", and says Preferences in every text that sends the user to that window. "Settings" stays for what is set.
2. A button with words of the program's own keeps its icon with `CDialog::Button(CDialog::Ok, tr("Import"))`; a plain text has none.
3. A label with messages in a `CDialogWindow` goes to `setMessageLine(label)`, after `setContents()`, and out of the program's own layout (D-080).

## Moving to library 7.0.84 (no colour in the code)

1. `addColourGroup`, `ProgramRole` and `ColourTable::programColoursGivenAlone()` are gone. An application's own colours stand in two UI theme files that
   come with it: `chrono::useApplicationColours(darkPath, lightPath)` ([how](docs/look-and-scaling.md)). `ColourTable::colour(application, name)` reads them.
2. In a UI theme file they are in `"applications"`, each application with a part of its own. `"group"` of older files is still read.
3. What the search of a window with sections finds is marked in shades of the base colour Warning.

## Moving to library 7.0.83 (files with clear names)

1. `chrono/dialog/drop_answer.h` is `chrono/drag_and_drop/drop_answer.h`.
2. `chrono/look/main_window.h`, with `mainWindowOf`, `setMainWindowOf` and `centreOnMainWindow`, is `chrono/look/window_centring.h`.
3. The built-in UI themes in the resources are `:/chrono/ui-themes/ui-theme-dark.json` and `ui-theme-light.json`. The files of users stay as they are.
4. A dialog that Qt opens by itself, such as the properties of a printer, has no minimize button under KWin on X11 either.

## Moving to library 6.0.82 (the window Settings)

1. The window Settings is a `CPreferencesWindow` (`chrono/sections_window/c_preferences_window.h`): it is made as `CSettingsWindow` was.
   `CSettingsWindow` is what Settings and Keyboard Shortcuts share, and can't be made by itself. A function that takes either keeps `CSettingsWindow&`.
2. Every dialog box is at least 420 pixels wide at 100%, and shows its whole title.
3. Under KWin on X11 dialog boxes and dialog windows have the window type "utility", so they have no minimize button and aren't in Alt+Tab
   ([why](docs/dialog-window.md#the-buttons-of-the-title-bar)).

## Moving to library 5.1.80 (our own modal)

No window of the library is modal for Qt any more, `CMessageBox` excepted: [our own modal](docs/window-blocker.md) takes its place (D-073).

1. `QApplication::activeModalWidget()` doesn't know these windows: use `CWindowBlocker::current()`, also in the program's tests.
2. A dialog of Qt that the program opens with `exec()` goes through `CWindowBlocker::ask(&dialog)`. A dialog of its own becomes a `CDialogBox`, or a
   `CDialogWindow` with `setBlocking(true)`; `setModal(true)` goes.
3. Where the program closes a window itself while a dialog may stand in front of it: `CWindowBlocker::close(window)`.
4. A Settings window, every other `CSectionsWindow` and the About box have no minimize button. `CSectionsWindow` is a `QDialog` now; Esc and Enter do in
   it what they did.
5. `CDialogWindow::setStaysOnTop` is gone: every one stands on top of its own program.
6. A program that drags something of its own between instances uses `CDropSender` and `chrono::drop_answer` (D-074).
7. A window that saves a file is a `CSaveFileDialog`: it says when no file can have the typed name (`chrono::canBeFileName()`), and asks with a `CDialogBox` whether a file may be replaced, where Qt would ask with a box that is
   modal for Qt.
8. A label for a message is a `CWrappedLabel` where a long word may stand in it.

## Moving to library 5.1.76 (a dialog box for each step of the update)

`CUpdateDialog` is gone, with `chrono/updates/c_update_dialog.h`: [`CUpdateSteps`](docs/updates.md) takes its place (D-071). In a program:

1. `#include "chrono/updates/c_update_steps.h"`, and `new CUpdateSteps(updater, mainWindow)` in place of `new CUpdateDialog(updater, mainWindow)`.
2. `offerWhenFound()` and `serve(aboutBox)` are called as before. It is no window: the box on the screen is `box()`, which is null when there is none.
3. A program that carries the library's texts in a catalog of its own renames the context `CUpdateDialog` to `CUpdateSteps`, and translates the new
   text "Downloading update".

## Moving to library 5.1.75 (the dialog box and the dialog window)

New: [`CDialogBox`](docs/dialog-box.md) and [`CDialogWindow`](docs/dialog-window.md) (D-070). A program that names none of the classes below builds
unchanged. `CMessageBox` is as it was, and may stay; new code uses `CDialogBox`.

1. `FixedDialog` is gone, with `chrono/look/fixed_dialog.h`: a box on it becomes a `CDialogBox` with a part of its own (`setPart`).
   `chrono::centreOnMainWindow(window)` is unchanged (since 7.0.83 in `chrono/look/window_centring.h`).
2. `CKeyDialog` and `CReassignQuestion` are gone: `CKeyQuestion::newKey` and `CKeyQuestion::reassign` ask as before.
3. The boxes of the Settings window and of Keyboard Shortcuts open centred on the main application window, not on the Settings window. A Settings window
   without a parent names it: `chrono::setMainWindowOf(settingsWindow, mainWindow)`; without that they open on the Settings window.
4. `CAboutBox` is a `CDialogWindow`. `about->keepPlace(settings, "about-window")` keeps its place and size; a program that made a `WindowPlace` for it
   may keep that.
5. The box in which a new key is pressed has a fixed size, and both boxes of the shortcuts have the spacing of every dialog box.
6. The program's tests that look for a `CMessageBox` from the Settings window look for a `CDialogBox`.

## Moving to library 5.0.72 (new built-in themes)

**Every program gets a new look, dark and light; nothing in its code changes.** The built-in themes have new colours, and links of their own
(D-066). A program that needs a link reads it from the table with `followed(role)`; `baseOf(role)` is only the standard link of a UI theme file
that names none. UI theme files, also older ones, keep their look.

A text box of several lines (`QTextEdit`, `QPlainTextEdit`) has the border of fields, and their focus outline (D-067). The border of the
license in the About box is `GroupBorder` when the program gives no colour (D-068).

## Moving to library 4.0.71 (no Prominent)

The shade `BaseColour::Prominent` is gone (D-064): a line that names it no longer compiles, and names `BaseColour::Featured` instead.
`SelectedFill` and `GroupRowBackground` follow `Featured`. The built-in themes and older UI theme files keep their look.

A text box of several lines (`QTextEdit`, `QPlainTextEdit`) has the background of fields, `FieldBackground`, in place of that of lists
(D-065). A program has nothing to do for it.

## Moving to library 4.0.69 (the eight shades)

Library 4.0.69 gives the shades other names and adds one (D-062). The names of the roles do not change. **Two names stay and now mean
another shade**, so the compiler does not point them out: change every line that names a shade, in this order.

| Before 4.0.69 (`BaseColour::`) | From 4.0.69 (`BaseColour::`) |
|---|---|
| `Subdued` | `Secluded` |
| `Neutral` | `Background` |
| `Present` | `Neutral` |
| `Emphasized` | gone; `SelectedFill` follows `Prominent` (from 4.0.71 `Featured`) |

New is `Subdued`, between `Secluded` and `Background`, for the inside of radio buttons and checkboxes. `Shadow`, `Featured`, `Prominent` and
`Highlight` stay. The built-in themes keep their other colours, and older UI theme files keep their look. The table below has the names of
library 4.0.51 to 4.0.68.

## Moving to library 4 (the shades)

Library 4 renames three base colours and adds eight (D-044). The names of the roles do not change. A program that names
one of these in its code changes it:

| Library 3 (`BaseColour::`) | Library 4 (`BaseColour::`) |
|---|---|
| `Surface` | `Subdued` |
| `Background` | `Neutral` |
| `Raised` | `Present` |

New are `Featured`, `Prominent`, `Highlight` and `Emphasized`, and `GradientPressedTop`, `GradientPressedBottom`,
`GradientDisabledTop` and `GradientDisabledBottom`. The built-in themes and older UI theme files keep their look. In the Qt
palette, `Light` and `Midlight` are now `LineSoft`.

Since 4.0.52 a theme has links of its own from the roles to the base colours (D-045): `ColourTable::followed(role)` gives
the base colour a role follows in that theme, `setFollowed(role, base)` links it to another one, and `baseOf(role)` is the
standard link. No role follows another role any more, so `roleFollowed` is gone.

A UI theme file saved by the UI Theme Editor also has its colours in HSV, for the editor alone (D-046). `loadUiTheme` uses
the RGB table and leaves the rest alone. A program that has parts of its own to add to a theme gives them to `saveUiTheme`
as `added`.

The file windows of Import and Export keep their place and size in the settings given to `CSettingsWindow`, under
`settings-window/import-place` and `settings-window/export-place` (D-047); since 7.1.103 every window of a program, and its File menu, uses these two. A program has nothing to do for it.

## Moving to library 3 (the colour table)

Library 3 replaces the 51 named colours of library 2 with a colour table ([look and scaling](docs/look-and-scaling.md)):
19 base colours, and 51 roles that are each a base colour or a shade of one. A program on library 2 changes these
lines:

1. `#include "chrono/look/theme.h"` stays for `Theme` and `useTheme`; add `#include "chrono/look/colour_table.h"`
   for the table and `#include "chrono/look/window_colours.h"` for `coloursOf` and `giveOwnColours`.
2. `themeColour(ThemeColour::X)` becomes `coloursOf(widget).colour(ColourRole::Y)`, where `widget` is the widget
   being painted, so a window with colours of its own gets its own. Without a widget, `coloursOf(nullptr)` gives the
   program's.
3. `themeColour(ThemeColour::X, dark)` becomes `ColourTable::dark().colour(ColourRole::Y)` or
   `ColourTable::light().colour(ColourRole::Y)`.
4. `usesDarkColours()` becomes `coloursOf(widget).isDark()`.
5. `useDarkColours(dark)` goes: `useTheme(theme)` sets the program's colours.
6. `CWindowLook::Parts::frameColour` and `CWindowLook::frameColour` take the widget being painted.
7. The names, library 2 on the left:

| Library 2 (`ThemeColour::`) | Library 3 (`ColourRole::`) |
|---|---|
| `Window` | `WindowBackground` |
| `Separator` | `WindowSeparator` |
| `Frame` | `GroupBorder` |
| `WindowText` | `Text`; the title of a group is `GroupTitle` (3.1.49) |
| `Text` | `FieldText`, and `ListText` for lists, trees and tables (3.1.44) |
| `Placeholder` | `TextPlaceholder` |
| `DisabledText` | `TextDisabled` |
| `BrightText` | `TextAlarm` (now the danger red) |
| `Link` | `TextLink` |
| `LinkVisited` | `TextVisited` |
| `Highlight` | `SelectionBackground` |
| `HighlightedText` | `SelectionText` |
| `Focus` | `FocusRing` |
| `Button` | no role: `coloursOf(widget).base(BaseColour::Neutral)` (before 4.0.69: `Present`; before library 4: `Raised`) |
| `ButtonTop`, `ButtonBottom`, `ButtonPressed`, `ButtonBorder`, `ButtonText` | the same; the bottom of a pressed button is `ButtonPressedBottom`, a disabled button is `ButtonDisabledTop`, `ButtonDisabledBottom` and `ButtonTextDisabled` (3.1.49) |
| `Base` | `ListRowBackground` (a field: `FieldBackground`) |
| `AlternateBase` | `FieldAlternateRow` |
| `FieldBorder` | the same |
| `ViewBorder` | `ListBorder` |
| `HeaderTop`, `HeaderBottom`, `HeaderBorder` | the same; the text of a header is `HeaderText` (3.1.45) |
| `TooltipBase` | `TooltipBackground` |
| `TooltipText` | the same |
| `MenuBase` | `MenuBackground`; the text of menus and dropdown lists is `MenuText`, that of the menu bar `MenuBarText` (3.1.48) |
| `ScrollbarGroove`, `ScrollbarHandle`, `ScrollbarHandleHover` | the same |
| `SliderGroove`, `SliderFill`, `SliderHandle`, `SliderTick` | the same; the border of the handle is `SliderHandleBorder`, no longer `ButtonBorder` (3.1.47) |
| `IndicatorBorder` | one per state: `RadioOffBorder`, `RadioOnBorder`, `TickOffBorder`, `TickOnBorder`, and the same with `Disabled` before `Border` (3.1.46) |
| `IndicatorMark` | `RadioOnMark`, `TickOnMark`; disabled: `RadioOnDisabledMark`, `TickOnDisabledMark` (3.1.46) |
| `IndicatorFill` | one per state, like the borders, with `Background` (3.1.46) |
| `Icon` | the same |
| `Danger` | `MessageDanger` |
| `Light`, `Midlight`, `Mid`, `Dark`, `Shadow` | `EdgeLight`, `EdgeMidlight`, `EdgeMid`, `EdgeDark`, `EdgeShadow`; since 3.1.27 gone: sunken and raised frames are `FrameLight` and `FrameDark` |
| `IconFolder`, `IconInformation`, `IconWarning`, `IconCritical`, `IconOnColour` | removed, nothing used them |

### Library 3.1 (UI theme files)

A program on library 3.0 builds on 3.1 unchanged; nothing on screen changes. What 3.1 adds:

1. The built-in dark and light themes are UI theme files, `src/ui-themes/ui-theme-dark.json` and `src/ui-themes/ui-theme-light.json`
   (`.ini` files before 3.1.50), built into the library. `ColourTable::dark()` and `ColourTable::light()` read them.
2. `#include "chrono/look/ui_theme_file.h"` gives `loadUiTheme(path, problem)` and
   `saveUiTheme(path, table, program, version, problem)`: a UI theme is a section `ui-theme` of its own, so the file
   can hold other sections too. Since 3.1.50 a UI theme is saved as JSON, and read from JSON, XML and the older files
   (D-043); the calls are the same. The [UI Theme Editor](docs/ui-theme-editor.md) makes such files.
3. `useColours(table)` (in `theme.h`) shows a table at once in every window that has no colours of its own;
   `useTheme(theme)` uses it.
4. `ColourTable::setShade(role, shade)` made a role another shade; it is gone since 3.1.26, when the shades of a base colour went.
5. New: the base colour `Warning`, and the roles `SplitterBar` (the bar between a list and its preview panel),
   `TextSecondary` (grey explanation text), `GroupRowBackground` (the group rows of a list), `KeyFree` and `KeyTaken`
   (the orange and red keys of the key dialog). A program that paints these itself can take them from the table.
6. Since 3.1.14: the [preview panel](docs/preview-panel.md) part, `CPreviewPanel`, with the roles `SplitterGrip` (the
   dots on the splitter bar), `PreviewTab` and `PreviewTabArrow` (the handle bar's tab and its arrow), which makes 54
   roles; and `WindowPlace::setFirstPlace(window, place)`, where a window opens while no place is kept.
7. Since 3.1.15: `CPreviewPanel` behaves as Chrono IP Scanner's details pane: a switch shared by several panels,
   `followSection()` for a Settings page, the handle bar right of the list. Its constructor takes the section that
   holds the list and the button; `splitter()` replaces `widget()`. `WindowPlace` sizes a window when it is made, so
   an open panel opens inside the kept or first size.
8. Since 7.1.99: `chrono::keepPlaceOfDialog(&dialog, settings, "windows/open")`, for a window for a file, a folder, a color or printing, called right before it shows. It opens at the size and
   place where the user left it, the first time in the middle of the main window, and always whole on the screens. Give each kind of window a key of its own.

## Windows

The library is developed on Linux. It builds on Windows too, with Microsoft's compiler and Qt 6.10.2: the library, its tests, the example and the UI Theme
Editor. All its tests run there (7.0.94), without a window of Windows itself: no user has tried it yet. In a command window of the Visual Studio build tools (after `vcvars64.bat`), in the folder of the library:

```
cmake -S . -B build-windows -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:\Qt\6.10.2\msvc2022_64
cmake --build build-windows
set PATH=C:\Qt\6.10.2\msvc2022_64\bin;%PATH%
ctest --test-dir build-windows --output-on-failure
```

Chrono Text 1.2.172 is the first program that starts on Windows with it. The code has these Windows parts, which no user has tried:

1. Look and scaling, dialog box, message box, About box, pop-up placement, regional formats, sections and Preferences windows, keyboard
   shortcuts: the same code as on Linux. On Windows the OK, Apply and Cancel buttons of the Preferences window have no
   icons.
2. Restart (`CProgramRestart`): the program is started again by a hidden PowerShell helper, which waits until the old
   process is gone (at most 30 seconds), and then starts it.
3. Updates (`CUpdater`): no PackageKit and no DBus (CMake leaves out Qt's DBus on Windows). A copy counts as installed
   by the setup when `unins000.exe` stands beside the program file. The offer is the release's file that ends in
   `-x64-setup.exe`, checked against GitHub's SHA-256 fingerprint like the Linux packages. Install starts that setup
   through Windows itself, and `CUpdater` emits `quitRequested()`: the program then closes, so that the setup can
   replace it. The step stays "Update downloaded", so when the program doesn't close, because the person cancelled a
   question about unsaved work, Install can be chosen again. Starting the new version afterwards is the setup's work, not the library's. A program connects
   `quitRequested()` to its own closing, as it connects `restartRequested()` on Linux ([updates](docs/updates.md)).
4. What a Windows package needs for the update: Qt's TLS plugins beside the program, in `tls/` of its plugins folder,
   with the Schannel backend (`qschannelbackend.dll`); and a release on GitHub with the setup as a file whose name
   ends in `-x64-setup.exe`. The package also carries `fonts/OFL.txt`, as on Linux.

What fails on Windows in a program with the library is a fault of the library, and goes to the owner
(rule 5).

## License

The Chrono C++ library is free software under the GNU Affero General Public License, version 3 only
(AGPL-3.0-only), like every Chrono program: `LICENSE` holds the text. The Noto Sans fonts in `fonts/` are under the
SIL Open Font License (`fonts/OFL.txt`).

## Rules of the library

1. Its version numbering follows the same rules as every Chrono program. The version lives in one place: the
   `project(chrono-cpp-library VERSION x.y.z)` line of `CMakeLists.txt`. Every change raises z, which only goes up
   and is never reset. A new feature raises y. A breaking change, where a name or call that a program uses changes or
   goes away, raises x, and y goes back to 0. For example, from 1.1.1: a fix gives 1.1.2, a feature 1.2.3, a breaking
   change 2.0.4.
2. Every C++ and CMake file shows its own version and version history right after its `#include` lines (or its
   `project()` line), newest entry first.
3. A class that is added, renamed or removed changes [docs/class-hierarchy.md](docs/class-hierarchy.md) in the same
   version.
4. Nothing in it names a program that uses it, stands in that program's namespace, or includes that program's headers.
   The look is in namespace `chrono`; the C-classes stand in no namespace.
5. For now only Chrono Text's coding chat changes it. When another program's chat finds that the library lacks
   something it needs, or has a fault, it never changes the library and never keeps or writes its own copy to get
   around it: it tells the owner what is missing or wrong, and the owner has it added to or fixed in the library.
6. Every group has its own tests. They run offscreen with `ctest` and pass before every commit.
7. Its repository is https://github.com/rob-vandenberg/chrono-cpp-library; a program builds from a tag, never from main.
