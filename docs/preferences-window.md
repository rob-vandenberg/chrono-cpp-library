# The Preferences window

`CPreferencesWindow` (`src/chrono/sections_window/c_preferences_window.h`) is the window Preferences of a program. What it shares with
Keyboard Shortcuts (`CShortcutsWindow`) is in the class both stand on, `CSettingsWindow`
(`src/chrono/sections_window/c_settings_window.h`, D-075): a sections window whose pages are
`CSettingsSection`s, with Restore Defaults, Import..., Export..., OK, Apply and Cancel. Every control takes effect at once; the
window saves, puts back or restores the defaults of every page. A page keeps what was last saved; closing with changes
asks whether to save them.

```cpp
CPreferencesWindow window("My Program", &settings, QSize(760, 600), QSize(760, 600));
window.addSection(new CGeneralSection(general));          // CGeneralProgram: languages, theme, scaling, factory reset
window.addSection(new CRegionalFormatsSection({.groups = {CRegionalFormats::Group::Date}}, settings, use));
CKeyboardShortcutsSection::addTo(window, shortcuts);      // CShortcutProgram: the program's commands
window.show();
```

The second size is the smallest one, the same in every language; a page that needs more room gets a scroll bar (D-090).

A page of a program's own derives from `CSettingsSection`: it adds its groups with `addGroup` (a heading over a rounded
frame), and implements `title`, `hasChanges`, `save`, `revert`, `restoreDefaults`, and for Export and Import `write`
and `load`. `CGeneralSection` takes a program's own General settings with `insertGroup`. Its themes stand in two columns: Light, Dark and Follow the system, and High-contrast light, High-contrast dark and Custom, with
Import Theme... to the right of Custom. Custom is gray until there are colours (D-085); `CGeneralProgram::customTheme()` has them.

Export and Import are those of the whole program ([import and export](import-and-export.md)); each of their file windows keeps its
place and size in the settings (D-047). `example/main.cpp` is a complete
program with the General, Regional Formats and Keyboard shortcuts pages.
