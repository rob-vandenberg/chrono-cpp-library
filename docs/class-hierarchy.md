# Class hierarchy

Every class of the library, by what it is built on: an indented class inherits from the class above it. A class
that is added, renamed or removed changes this page in the same version.

```
QWidget
├── CPreviewHandleBar                  the preview panel's handle bar beside the list
├── CSettingsSection  (+ CSettingsPart)  one page of a Preferences window
│   ├── CGeneralSection                General (with Check for updates)
│   ├── CRegionalFormatsSection        Regional Formats
│   └── CKeyboardShortcutsSection      the shortcuts page
├── CScaleSlider                       the UI scaling slider
├── CKeyCatcher                        in a CDialogBox: enter a shortcut
└── CReassignWords                     in a CDialogBox: "already used, reassign?"

QDialog
├── CDialog                            what dialog boxes and windows share: scaling, spacing, buttons, our own modal
│   ├── CDialogBox                     a box that tells or asks something
│   └── CDialogWindow                  a window that can be resized, beside the main window or blocking it
│       ├── CAboutBox
│       ├── CPartsDialog               a tick box for each part to import or export
│       ├── CExistingFileDialog        an export to a file that exists: overwrite, merge or rename
│       └── CSectionsWindow            the window with sections on the left
│           └── CSettingsWindow        what the two below share: OK / Cancel / Apply, unsaved changes, Import and Export
│               ├── CPreferencesWindow Preferences
│               └── CShortcutsWindow   Keyboard Shortcuts
└── CMessageBox                        of before CDialogBox

QObject
├── CWindowBlocker                     our own modal: which windows are blocked
├── CDropSender                        what became of something that was dragged away
├── CPreviewPanel                       a list's preview panel: open, close, outward, kept
├── CUpdater                           check, download, install, restart
├── CUpdateSteps                       the update's dialog boxes, one for each step
├── CPopupPlacement
├── CKeyPairs
├── CSectionKeys
├── UnderlinedLetters                  Alt+letter underlines
├── WindowPlace                        a window's size and place
└── ProgramScaleNotifier

QProxyStyle          └── ScaledStyle         the look and the scaling, with its own colour table
QLineEdit            └── CSearchField
QLabel               └── CWrappedLabel       a text that wraps, also in a long word
QDialogButtonBox     └── CSettingsButtons
QStyledItemDelegate  └── CRowEnds
QSlider              └── CArrowSlider
QToolButton          └── CIconButton         a small round button with an icon or a symbol
QSplitter            └── CPreviewSplitter    the bar between a list and its preview panel
QEvent               └── CKeyPairEvent

QFileDialog (Qt)
└── CSaveFileDialog                    Qt's window for saving, with our own question about a file that exists

Stand-alone (no base class)
├── CRegionalFormats
├── CProgramRestart
├── CWindowLook
├── ColourTable                        a theme's base colours and the roles made from them
├── CPageSearch
├── CKeyQuestion
├── CPassingSettings
├── CSettingsPart                      settings saved, put back, exported and imported as one
├── CImportExport                      the one import and export of a program
├── CProgramParts                      what a program tells them
│   └── CWindowParts                   the settings, UI theme and shortcuts, from the program's windows
├── ExportFile                         the file of Export and Import
├── CCustomUiTheme                     the colours of the theme Custom, and their file
├── VsCodeColours                      every colour VS Code shows with a theme
├── CGeneralProgram                    what a program tells General
└── CShortcutProgram                   what a program tells Keyboard Shortcuts

Functions only (no class)
├── chrono::drop_answer                the receiver's side of a drop
├── CSectionDivider                    the thin line between two sections in a sections window
├── CUpdateCheck                       when to check, versions, package names
├── CSettingsFile                      the settings as a part of a file of Export
├── vs_code_theme, vs_code_ui_colours  themes for VS Code, and the colours of the windows in them
└── chrono:: look functions            exact fonts, theme painting, per-window colours, UI theme files,
                                       useLibraryLook()

Plain data (struct)
├── CKeyboardLayout                    which key gives a sign with Shift, on the keyboard in use
├── CImportedSettings                  what an Import read
├── CSettingsFileDialogs               the windows that ask for the files of Export and Import
├── CFoundFile, CChosenParts           what a file holds, and what the user chose of it
├── VsCodeTheme, VsCodeTokenRow        a theme for VS Code
├── CRowEnd                            what stands at the right of a row
├── ApplicationColour                  a colour that only one application has: a base colour it follows, or its own
└── CUpdateCheck::Release, ReleaseFile, Offer
```

The folder of each group is under `src/chrono/`; its page in `docs/` describes it. The classes of the UI Theme
Editor, a program of its own, are on [its page](ui-theme-editor.md).
