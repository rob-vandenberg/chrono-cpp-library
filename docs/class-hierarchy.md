# Class hierarchy

Every class of the library, by what it is built on: an indented class inherits from the class above it. A class
that is added, renamed or removed changes this page in the same version.

```
QWidget
├── CPreviewHandleBar                  the preview panel's handle bar beside the list
├── CSettingsSection  (+ CSettingsPart)  one page of a Settings window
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
│       └── CSectionsWindow            the window with sections on the left
│           └── CSettingsWindow        what the two below share: OK / Cancel / Apply, unsaved changes, Import and Export
│               ├── CPreferencesWindow Settings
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
├── CGeneralProgram                    what a program tells General
└── CShortcutProgram                   what a program tells Keyboard Shortcuts

Functions only (no class)
├── chrono::drop_answer                the receiver's side of a drop
├── CSectionDivider                    the thin line between two sections in a sections window
├── CUpdateCheck                       when to check, versions, package names
├── CSettingsFile                      Export and Import of the settings file
└── chrono:: look functions            exact fonts, theme painting, per-window colours, UI theme files,
                                       useLibraryLook()

Plain data (struct)
├── CImportedSettings                  what an Import read
├── CSettingsFileDialogs               the titles and filter of Export and Import
├── CRowEnd                            what stands at the right of a row
├── Shade                              a role's base colour and how much lighter or darker
├── ProgramRole                        a role a program adds, with its shade in both themes
└── CUpdateCheck::Release, ReleaseFile, Offer
```

The folder of each group is under `src/chrono/`; its page in `docs/` describes it. The classes of the UI Theme
Editor, a program of its own, are on [its page](ui-theme-editor.md).
