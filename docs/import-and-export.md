# Import and export

One import and one export for every Chrono program (`src/chrono/import_export/`, D-085). The user picks a file of any kind, the program looks what is in it, and
the user ticks what comes in; or the user ticks what goes out, and it goes into one file.

## What the user sees

The window where the files to import are chosen is called "Import from...", the one for saving an export "Export to..." (D-093).

1. **Import.** The title bar names the file, "Import - theme.json". The first line says what the file is ("This file was made by Chrono Text. You can import these parts:"), with a tick box below it for each part:
   Settings, User-interface theme, Editor themes, Keyboard shortcuts, User Defined Languages. A part shows only when the file holds it, this program has it, and it is meant for this
   program: settings, shortcuts and languages of the user are only for the program that made them, a UI theme is for every program, editor themes are for a program with a text area. A line
   says what can't be used here. When nothing fits, only that message comes. Of several files, each has its own turn; Cancel ends the import.
2. **What is ticked at first.** From a menu everything. From a window only the part of that window; it waits there for Apply, and every other part that the user ticks counts at once.
   When a file holds only the part of that window, the dialog is skipped, except for the shortcuts: they replace keys in use, so their dialog always shows.
   From a menu the dialog has a tick box "Preview" at the left of its buttons, when the file holds a theme that this program can use. While it is ticked, all windows show the ticked
   themes; a theme that is unticked goes back to its former colours. It is gray while no theme is ticked. Nothing is kept before Import: Cancel, Esc and closing the dialog bring back what was
   there. The program remembers the choice (`settings-window/import-preview`), off the first time. Below the parts is "Activate theme after import", ticked each time and gray while no theme is
   ticked: the imported themes are in use after Import, whatever settings of the same file say. Without it they are only added: the UI theme becomes the colours of Custom, which show only
   when Custom is in use already. In the windows there is no Preview and no Activate: they show their own part before Apply anyway.
3. **Export.** "Choose what you want to export:" with the same boxes, for the parts there are, then the window for saving with a name such as "Chrono Text 2026-12-25.json".
   Everything goes into that one file. When it exists, a window says what it holds and what is exported: Overwrite, Merge, Rename or Cancel. Merge replaces the
   same parts and adds the others; editor themes and the languages of the user go one by one, by name. Everything else in the file stays, also that of other programs. Merge is there only for a file of a
   Chrono program that can be read, and is then what Enter does. Rename goes back to the window for saving. The old file stays whole when the new one can't be written.
4. **Import Theme...** on the page General takes a UI theme file or a theme for VS Code, shows its colours at once and chooses Custom; Apply keeps them, Cancel brings the former theme back.

## The file

`export_file.h` shows the format. The settings, the shortcuts and the languages of the user stand under the name of their program, so one file can hold several programs; the UI theme is shared; the
editor themes stand by their names. Files of every older version are read too. What a later version adds stays in the file when something is merged into it.

## What a program gives

A program with a window Preferences and nothing more does nothing: its window makes an import and an export of its own. Any other program makes one `CImportExport` for all its windows and
for its File menu:

```cpp
class MyParts : public CWindowParts { ... };  // only for editor themes, languages of the user, or files of other programs

m_importExport = std::make_unique<CImportExport>(
    std::make_unique<CWindowParts>("My Program", &settings, &general,
                                   CWindowParts::Window{.open = [this] { return m_preferences; }, .make = [this] { return makePreferences(); }},
                                   CWindowParts::Window{.open = [this] { return m_shortcuts; }, .make = [this] { return makeShortcuts(); }}),
    &settings);
preferences->setImportExport(m_importExport.get());  // each window, when it is made
m_importExport->importFiles(mainWindow);              // File > Import...
m_importExport->exportFile(mainWindow);               // File > Export...
```

`CWindowParts` has the settings, the UI theme and the shortcuts ready, from the windows of the program: the one that is open, or one that is made for a moment and never shown.
A program with editor themes derives from it (`CProgramParts` says what each function does), and gives `update` what its older versions wrote.

A program with editor themes activates them in `activate()`, which comes after every `take()`, when `CChosenParts::themes` is `Activated`; with `Added` it chooses none. It takes the theme that its preview shows.
It shows them in a preview with `canPreview()` and `preview()`; it calls those of `CWindowParts` first, which show the UI theme as Custom. The preview ends before
Import does its work, so that `prepare()` and `take()` find everything as it was. While it shows, `customTheme().isNew()` keeps `save()` from keeping it.

`CGeneralProgram::customTheme()` returns the program's one `CCustomUiTheme` (`src/chrono/look/c_custom_ui_theme.h`), which keeps the colours of Custom in a file that the program names. The
program makes it before it shows its theme, and `setTheme(Theme::Custom)` shows those colours each time.

A program can bring files with shortcuts, such as those of another program: export files with only its shortcuts. It names their folder once:

```cpp
m_importExport->setShortcutFilesFolder(folder);
```

Import... in Keyboard Shortcuts opens that folder the first time, and later the folder last used there (`shortcuts-window/last-used-folder`). The other imports and the exports share `settings-window/last-used-folder`; an export never proposes the program's folder.

A program that recognizes themes for another program in `findOther()` gives the kind `OtherTheme` and the name of that program (`CFoundFile::program`): the dialog says "This is a theme for ...".
With the kind `OtherShortcuts`, for the shortcuts of another program, it gives that name too: "This file has the keyboard shortcuts of ...".
With `OtherLanguages`, for the languages that the user defined in another program: "This file has user defined languages of ...". The languages are taken last, after `activate()`: they
can bring colours for the theme that is in use then.

## Themes for VS Code
`src/chrono/vs_code_themes/` reads them: `vs_code_theme::in(path)`, with the themes they include; `VsCodeColours` gives every colour that VS Code would show, also those that a theme leaves out
(the table is `vs-code-ui-colours.json` beside it); `vs_code_ui_colours::from(theme)` makes the colour table of the windows.
