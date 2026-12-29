# Development log of Chrono Cpp Library

Append-only: one entry per finished task.

1. 2026-12-18, 1.0.0: the shared windows, the look and scaling, pop-up placement, localization and restart
2. 2026-12-18, 1.1.0: the update (check, download, install, restart) with its window, Check for updates in General, and the restart of an installed program
3. 2026-12-18, 1.1.1: every group has its own tests; README.md is the guide for switching a program to the library; docs checked against the headers; class hierarchy
4. 2026-12-18, 2.0.2: Localization is renamed Regional Formats; the old settings keys are taken over once
5. 2026-12-18, 2.0.3: An Import of a file with the old localization keys no longer counts them as skipped
6. 2026-12-18, 2.1.4: Regional Formats: a short date in a format of the user's own (Custom), the long date, the legend of the letters, shortDate() and longDate()
7. 2026-12-18, 2.1.5: useTheme shows a theme's named colours and palette together; the example shows its theme, so its dropdowns are dark in the dark look
8. 2026-12-18, 2.1.6: useTheme in the README and docs/look-and-scaling.md; the example shows its saved theme, follows the desktop with System, and its check leaves no settings file behind
9. 2026-12-18, 2.1.7: the example shows its saved scaling, at the start and when it changes on the General page
10. 2026-12-18, 2.2.8: Regional Formats: names of days and months in the program's language (setProgramLanguage), the date together at the top, the legend against the right edge, headings Short date and Long date; the library's translation catalog; the example shows every group in 13 languages, switched at once and kept
11. 2026-12-18, 2.2.9: the library's texts translated in 12 languages (its own catalog, loaded by each program beside its own); the example shows every window text at once in the chosen language; test_translations; docs/translations.md and the README's switching guide
12. 2026-12-18, 2.2.10: list rows scale exactly with the window: each row ends at its exact place rounded down, never the taller line of the rounded font (the Settings list had a scroll bar above 100%); tree rows are their height at 100% scaled once; test_row_heights at all 31 scales; docs/look-and-scaling.md: the photocopier rule, the row rule and this trap
13. 2026-12-19, 2.2.11: one loop draws every tick mark; list rows divide the room their window states
14. 2026-12-20, 3.0.12: UI theme part 2: the colour table (13 base colours, 46 roles) and per-window colours
15. 2026-12-20, 3.1.13: The UI Theme Editor; UI theme files, the built-in themes as files
16. 2026-12-20, 3.1.14: UI Theme Editor round 2
17. 2026-12-20, 3.1.15: UI Theme Editor round 3
18. 2026-12-20, 3.1.16: The colour editor's roles are plain colour patches
19. 2026-12-20, 3.1.17: A text and its background on one row, a preview of each text
20. 2026-12-20, 3.1.18: Foreground and Background columns, code names in the captions
21. 2026-12-20, 3.1.19: The sample lists keep one selected row
22. 2026-12-20, 3.1.20: The colour editor's buttons above the section, and its own Settings window
23. 2026-12-20, 3.1.21: The colour picker shows every change at once
24. 2026-12-20, 3.1.22: The colour editor's buttons back in the top row
25. 2026-12-20, 3.1.23: A click on the selected sample row opens Selection and focus
26. 2026-12-20, 3.1.24: The UI Theme Editor keeps its own settings for the next start
27. 2026-12-20, 3.1.25: The 3-dot menu in the corner of both sample windows
28. 2026-12-20, 3.1.26: The colour system without percentages, with tick boxes, opacity and the circle colours
29. 2026-12-20, 3.1.27: Sunken and raised frames in the frame colours
30. 2026-12-20, 3.1.28: The Messages colours and the Dialogs menu
31. 2026-12-20, 3.1.29: CMessageBox::discard and the base boxes in their new order
32. 2026-12-20, 3.1.30: The sample message buttons in the order of the Dialogs menu
33. 2026-12-20, 3.1.31: Selected rows that are not the focused row are grey (SelectedFill, SelectedBorder); a found editor row is framed
34. 2026-12-20, 3.1.32: Toolbar, tabs and menus flat in their own colours; disabled icons in the disabled text colour; a row is a row, with Hover for a grey row under the mouse; no button background role
35. 2026-12-20, 3.1.33: Every list is in row mode or cell mode: in row mode every cell and the indent have the one state of the row; in cell mode each cell its own
36. 2026-12-20, 3.1.34: In row mode a tree shows its focus on the whole row, so a click repaints the whole old and new row at
    once, indent included; the focused row is found by the style, Qt gives selection and hover per row; no focus
    frame. The project setup: documents, decisions, scripts and push guard.
37. 2026-12-20, 3.1.35: Six separate backgrounds (FieldBackground, ListRowBackground, SidebarBackground,
    PreviewBackground, MenuBarBackground, GroupBackground); the menu bar, menus, progress bar, scroll corner, grid,
    size grip and toolbar separator flat in their roles; base fixes; in the UI Theme Editor Reset Defaults, Undo and
    Redo (10 steps), the "Clicked item" view and Ctrl+A / Ctrl+Shift+A; D-022 to D-025.
38. 2026-12-20, 3.1.36: The "Clicked item" title names what was clicked ("Clicked item: Progress bar"); a click
    on the progress bar shows all five of its colours, the part clicked framed.
39. 2026-12-20, 3.1.37: A busy progress bar is drawn by us: frame, empty part and a moving block in their roles
    (busy_progress.cpp moves the block while the bar is shown).
40. 2026-12-20, 3.1.38: DisabledBorder for disabled buttons and dropdowns (D-026); the sample message boxes do not
    block, their buttons do not close them, only the title bar's close button does (D-027).
41. 2026-12-20, 3.1.39: The click finder ran before the click took effect, so a row first showed its old state. A row,
    a tab and a menu bar item now show all their colours, with the state after the click framed (D-028).
42. 2026-12-20, 3.1.40: The sample main window's tree is a fixed showcase (D-029): 192.0.2.20 always blue through the
    view property chronoShowsFocus that ScaledStyle reads; five selected rows; no clicks or keys change it; 21 devices,
    two rows of empty background below them.
43. 2026-12-20, 3.1.41: The editor's own colour picker (D-030), built clean room from a specification in our own
    words: the HTML field takes #rrggbbaa, the preview box shows new above old over a checkerboard, a click on the old
    half puts it back. Qt's shared custom colours keep no alpha, so the custom colours are kept by the editor itself.
44. 2026-12-20, 3.1.42: The sample "Open ports" table selects whole rows, one at a time (D-031); a click on it shows
    all the row's colours as "Table row". The old local branch held-3.1.34-workaround was deleted (owner).
45. 2026-12-20, 3.1.43: The UI Theme Editor names the theme's file in its title, or the built-in theme; the base colour
    patches stand in one column; "Show code names" and "Show "follows …"" on the General page of its settings
    window, the code names then in a tooltip a click copies (D-032). The Factory Reset button was dropped: the
    settings window's factory reset already does it (owner).
46. 2026-12-21, 3.1.44: The text of fields and of lists are separate roles, FieldText ("In fields") and ListText ("In
    lists"), both following Text (D-033). Lists, trees and tables get ListText through their palette; dropdown lists
    keep the menus' palette and with it FieldText. An older file's text_in_fields gives both.
47. 2026-12-21, 3.1.45: Grey selected rows are flat; SelectedBorder and HoverBorder removed. New roles HeaderText,
    HeaderAlternateText, HeaderAlternateTop and HeaderAlternateBottom; the editor's rows Header, Header alternate and
    Border; the sample header toggle is on or off; the section Icons and glyphs (D-034).
48. 2026-12-21, 3.1.46: Twenty roles for the eight states of radio buttons and tick boxes in place of IndicatorBorder,
    IndicatorInside and IndicatorMark; the base colour LineStrong; a third column, Border, in the editor (D-035).
49. 2026-12-21, 3.1.47: Eight new slider roles: SliderHandleBorder (in place of ButtonBorder), SliderTickAlternate and
    six disabled ones that follow the enabled ones; ten rows in the editor; "follows" never names the row itself
    (D-036).
50. 2026-12-21, 3.1.48: MenuBarText, MenuBarTextDisabled, MenuText and MenuTextDisabled; menuPalette() writes menus and
    dropdown lists in MenuText; the editor's rows Main menu and Menu dropdown; a disabled menu in the sample's menu bar
    (D-037).
51. 2026-12-21, 3.1.49: GroupTitle, ButtonPressedBottom, ButtonDisabledTop, ButtonDisabledBottom and ButtonTextDisabled; the
    colour editor's sections in boxes with a row per state (role_layout.cpp), names without punctuation, the label "Theme",
    and the sample About window (D-038 to D-042).
52. 2026-12-21, 3.1.50: UI themes saved as JSON and read as JSON, XML and .ini, each format in files of its own
    (ui_theme_json, ui_theme_xml, ui_theme_ini); the built-in themes as dark.json and light.json, compared colour by colour
    with the .ini files before those were deleted; the editor's file dialogs (D-043).
53. 2026-12-22, 4.0.51: the shades Subdued to Emphasized and the gradients of a pressed and a disabled button; Surface,
    Background and Raised renamed; older files and the built-in themes checked against the look of 3.1.50, role by role
    (tests/ui-themes-3.1.50, D-044).
54. 2026-12-22, 4.0.52: every theme has its own links from the roles to the base colours, in the section "follow" of its
    file; a dropdown per colour in the colour editor; no role follows another role; the look of 4.0.51 checked role by role
    (tests/ui-themes-4.0.51, D-045).
55. 2026-12-22, 4.0.53: the colours of a theme also in HSV, for the UI Theme Editor alone; the switch Color space; Load
    and Save windows of its own with the choice HSV or RGB; one decimal checked for every RGB colour; the new file read by
    a build of 4.0.52 (D-046).
56. 2026-12-22, 4.0.54: a menu bar in the UI Theme Editor in place of its buttons; Save at once and Save as; Open asks about
    changes not saved; Reset defaults to the theme as last opened or saved; the colour picker and the windows of Open, Save,
    Import and Export remember their place (D-047).
57. 2026-12-22, 4.0.55: Help > About... and F1 in the UI Theme Editor, in its own colours; F1 for the sample About window; an About
    window without Check for Update and with a border colour of its own (D-048). The choice HSV or RGB stands above the file name
    and is called "Color space:" in the windows to open and to save (D-046).
58. 2026-12-22, 4.0.56: the buttons Main window and Settings window above the section in the UI Theme Editor (D-049).
59. 2026-12-22, 4.0.57: the rows of the UI Theme Editor on two lines, with the dropdown or the own patch in one place per colour;
    no greyed patches, no "follows"; every section fits in 705 pixels at 100% (D-050).
60. 2026-12-22, 4.0.58: "Sample text" on the second line of a row, in a column before the colours; the tick box level with the
    name, tested at four scales; the editor opens 800 pixels wide (D-051).
61. 2026-12-22, 4.0.59: the group boxes of the UI Theme Editor have their usual margins back; it opens 825 pixels wide (D-051).
62. 2026-12-22, 4.0.60: run-ui-theme-editor.sh only starts the finished editor. It built everything at every start, half a
    minute without a word, and two starts at once spoiled each other's build. The finished editor now comes with every version (D-052).
63. 2026-12-22, 4.0.61: the open menus and dropdown lists of the sample windows stay open while the editor is used: tool windows in
    place of popups, tried first under KWin for X11 and through Xwayland. One complete list of colours for the menu bar, menus and
    opened lists (D-053). Menus shown as another kind of window are placed inside their window too (c_popup_placement 4.0.61).
64. 2026-12-22, 4.0.62: CIconButton in the library, moved out of the UI Theme Editor's round button: nine colours in place of two,
    an icon or a symbol, measured by what is drawn. Older theme files keep their look, the HSV table too (D-054). Five Icon buttons
    in the sample main window. Found on the way: Qt draws no text without a pen, so a coloured symbol was missing on a button
    without a border; the test has that case now.
65. 2026-12-22, 4.0.63: toolbarIconFor, an icon that chooses its dark or light version each time it is painted, by the background it
    stands on (D-055). The samples chose theirs once; a dark editor with a light sample had OK, Cancel and the view buttons of its
    file windows for a light background, seen in a failing test first.
66. 2026-12-22, 4.0.64: the symbols of an Icon button are drawn from the Noto Sans file in the library; Play and three dots of that
    font in place of the star and the dots that came from fonts of the computer (D-056). test_icon_button runs once more without any
    font of the computer. Its measuring at 115% and up reached past the round background, and so said nothing; corrected.
67. 2026-12-22, 4.0.65: the button About box; the sample About box can stand on its own, without a window it belongs to (D-057). The
    name of an unticked row was a disabled label, left from before 4.0.57; it is now drawn in Text muted.
68. 2026-12-22, 4.0.66: last_themes.cpp keeps the last dark and the last light theme file and the side in use; the editor loads each when
    its side is first needed, and shows the Open window when there is none (D-058).
69. 2026-12-22, 4.0.67: the base colour Success, after Question in the enum, so that no number of an older one changes. An element can show
    a base colour beside its roles (`giveBaseColour`), which "Clicked item" shows first. `CPreviewPanel::keepWindowWidth()` (D-059).
70. 2026-12-22, 4.0.68: `keepWindowWidth()` in the sample main window (D-060). A Settings window closed on the page of an open panel grew by
    the panel's room at each opening; `WindowPlace::leaveOut()` keeps that room out of the size kept (D-061).
71. 2026-12-22, 4.0.69: the eight shades (D-062). A file without `secluded` is read with the older names (`baseColourOfOlderFile`), its HSV
    table too. Test files saved by 4.0.68 stand in `tests/ui-themes-4.0.68`.
72. 2026-12-22, 4.0.70: the text part of a number box and of an editable dropdown was left to Qt, which fills it with the palette's Base, the
    list row background. It now draws nothing over the box its parent painted; an editable dropdown is painted by us as a whole (D-063).
73. 2026-12-23, 4.0.71: Prominent is gone (D-064). Reading a file handles it and Emphasized as one kind, a shade that is gone (`GoneShade`).
    Test files saved by 4.0.70 stand in `tests/ui-themes-4.0.70`. Text boxes of several lines were in the palette's Base; they have a
    palette of their own now (D-065).
74. 2026-12-23, 5.0.72: the owner's two themes are the built-in themes (D-066). Every file is read onto the themes of 4.0.71, kept in
    `art/ui-themes/before-5.0.72`. Tests that name colours use those (`tests/themes_of_4071.h`). Text boxes of several lines had the group
    border and no focus outline (D-067), seen in a failing test first; the license in the About box had a fixed border colour (D-068).
75. 2026-12-23, 5.0.73: the new sections of the UI Theme Editor, `CSectionsWindow::addDivider()` and three pages of a program in the sample Settings
    window (D-069). A divider is kept as the number of the section it stands above, and is a row of the list with a number that is no section. The
    sample pages are the library's own General, Regional Formats and Keyboard Shortcuts, on data in memory.
76. 2026-12-23, 5.0.74: in `art/ui-themes/dark.json` `sidebar_background` follows `subdued` in place of `background`. The standard link
    (`baseOf`) stays `background`, so a UI theme file without that link keeps its look.
77. 2026-12-23, 5.1.75: CDialog, CDialogBox and CDialogWindow (D-070). The behaviour of CMessageBox was taken over; `test_dialog_box` compares the two part
    by part, at 100% and 150%. The room above the buttons is a margin of the row's widget: set on its layout, the box did not learn of the new height.
    `centreOnMainWindow` moved from fixed_dialog.cpp to main_window.cpp, unchanged.
78. 2026-12-23, 5.1.76: `CUpdateSteps`, five boxes in place of the one window `CUpdateDialog` (D-071). In a throwaway container with Ubuntu 26.04 and PackageKit
    1.3.4 (apt) AllowCancel became False when the installing itself began, and True again at its end. A Cancel in between was accepted all
    the same, and left the package unpacked but not set up; Cancel is gray there now. The room of an icon that is higher than the text and the part beside it
    went partly between those two; it goes below them now.
79. 2026-12-23, 5.1.77: File > Load built-in theme in the UI Theme Editor (D-072). The Save as window starts with an empty name while the theme has no file.
80. 2026-12-23, 5.1.78: a plain letter no longer clicks a button of a `CDialogBox` that holds a part of its own, such as fields (D-070).
81. 2026-12-23, 5.1.79: our own modal, `CWindowBlocker` (D-073), and `drop_answer` with `CDropSender` (D-074). Qt and the desktop keep a drag away from a modal
    window, so its sender could not tell a refusal from the desktop; tried first in a test program of its own on X11, Wayland and Windows. Qt tells a program's
    own `close()` as the user's, so `closeFrom()` comes before it. `QLabel` makes itself as wide as its longest word: `CWrappedLabel`. In a `QDialog` every
    button takes Enter and is drawn larger for it; a sections window switches that off for its buttons, and takes none of QDialog's keys.
82. 2026-12-23, 5.1.80: a refused drop reaches the sender on Wayland too. 5.1.79 sent the refusal back as Qt's link action, which Qt's Wayland part doesn't pass
    on, so the drop was never delivered and looked like one on the desktop; now it goes back as an action the system does pass on, and the word over the local
    connection says what it was. A window of ours that the drag was over and that says nothing counts as a refusal. What the
    drag itself reports counts for nothing: a program of someone else can report every action, and is nobody. Checked with the test program of its own on X11 and
    Wayland, with this library's code in it. `CSaveFileDialog` is new: our own question whether a file may be replaced, also for the export of Settings.
83. 2026-12-23, 5.1.81: documents only. Every document read against the code: README.md (the version, the tag of the CMake lines, the dialog boxes and dialog windows in
    the table of what each group replaces), REQUIREMENTS.md, ROADMAP.md (5.0.73 to 5.1.80), STATUS.md, AGENTS.md (the modules of Qt),
    docs/look-and-scaling.md (109 roles) and docs/ui-theme-editor.md (the classes of the editor).
84. 2026-12-23, 6.0.82: the minimize button of 5.1.79 was still there under KDE. The windows asked for none (`_MOTIF_WM_HINTS`), but KWin ignores that and gives
    one to every window of the usual types, `CustomizeWindowHint` or not, Qt's own message boxes included. The test of 5.1.79 looked at Qt's flags, which
    say nothing about it. Now `CDialog` has the type "utility" under KWin on X11, and `test_title_bar` asks a real KWin. A dialog of Qt's own that `CWindowBlocker::ask()` shows gets it too. That test also found that KWin
    gives such a window the keyboard only when it asks. The title of a box was measured in the program's font, not in that of the title bar. `CPreferencesWindow`
    is what only Settings has of `CSettingsWindow`.
85. 2026-12-23, 7.0.83: names and places of files (D-076). `CWindowBlocker` sees every dialog that is modal for Qt just before the desktop does, and leaves
    its minimize button out: a dialog that Qt opens from one of its own never went through `ask()`.
86. 2026-12-23, 7.0.84: no colour of the interface in the code (D-077). The old `addColourGroup` was never used by a program. `coloursInCode()` reads the lines of the
    source without their remarks, so that a colour in a remark is no finding, and reports also an exception that fits nothing any more. The custom colours
    of the picker are kept (D-078). Every document read against the code: ARCHITECTURE.md, REQUIREMENTS.md, ROADMAP.md, DECISIONS.md, README.md (the CMake lines,
    what library 3 called other names), docs/class-hierarchy.md, look-and-scaling.md, preview-panel.md, ui-theme-editor.md, and who decided what in D-030, D-038, D-043, D-066,
    D-067 and D-070.
87. 2026-12-23, 7.0.85: the window is called Preferences (D-079), in 12 languages; `CDialogWindow::setMessageLine()` puts a message in the 24 pixels above the buttons, and
    `CDialog::Button(CDialog::Ok, words)` keeps the icon of a button with a program's own words (D-080). The label of the message may not have the vertical policy
    Fixed: its size hint, for a width of its own choosing, is then the most it gets, and the last lines are cut off. docs/settings-window.md is docs/preferences-window.md.
88. 2026-12-23, 7.0.86: Cancel has its icon in the box of an update that is being installed too.
89. 2026-12-23, 7.0.87: only remarks: why three fixed colours stay in the code (nobody sees them, or no theme can give them). D-079 says which windows have the program's name.
90. 2026-12-24, 7.0.88: one "Follow the system" for the short and the long date (D-081). `CRegionalFormats` itself keeps the two together, so a program without the page
    does it too; settings and files of before are joined while they are read. The keys in the settings are the same.
91. 2026-12-24, 7.0.89: "Load application theme..." in the UI Theme Editor, and "Load library theme" (D-082). `application_theme.cpp` finds where the values of an
    application's colours stand in the text of a file and replaces only the changed ones: written again as a whole, Qt would put the names of the file in another order.
92. 2026-12-24, 7.0.90: both dates of Regional Formats stand in one grid, so their fields start at the same place; two grids each had labels of their own width.
    The legend keeps its room while it is hidden, so the frame keeps its height. The line below the sections of the UI Theme Editor says only what is true there (D-082).
93. 2026-12-24, 7.0.91: the gap above "Long date" on the page Regional Formats also stands above "Short date" (D-081); a heading now brings its own gap.
94. 2026-12-24, 7.0.92: the gaps above the headings of Regional Formats are 12, which makes the dates as high as the legend, so no room is kept for it any more (D-081).
    Every row rounds its height for itself, which gave 4 pixels at 125%, so the rows of the legend now divide the height of the dates among them. The title bar of the UI Theme Editor says what is loaded (D-083).
95. 2026-12-24, 7.0.93: no margin of 12 after the longest name in the list of sections. The width of a name is rounded up now, because a name that is a part of a pixel
    wider than its room is cut off.
96. 2026-12-24, 7.0.94: the library, its tests, the example and the UI Theme Editor build on Windows (Chrono Text's step 38, part A), and all tests run there. Only the tests
    changed: each gets a home folder and a Temp folder of its own, and the test of the editor types a name into the window in use, as a person does.
97. 2026-12-24, 7.0.95: the list of sections is at least 180 wide at 100%, in place of 160.
98. 2026-12-24, 7.0.96: CSaveFileDialog says when no file can have the typed name, such as "a:b" or "NUL" on Windows, and stays open; `chrono::canBeFileName()`.
99. 2026-12-24, 7.1.97: on Windows the step of an update stays "Update downloaded" while the program closes for its setup. "Installing update" refused every close, so the program could not end. The minor version goes
    up with Chrono Text 1.3, which has a setup for Windows.
100. 2026-12-24, 7.1.98: a window with sections is as wide as its widest page needs, also beside a scroll bar at the right. A longer language gave some pages a horizontal scroll bar. A few texts of the translations are corrected: one word for one thing in Danish, German, Italian, Dutch, Norwegian, Portuguese and Swedish.
101. 2026-12-24, 7.1.99: `keepPlaceOfDialog()`, for a window for a file, a folder, a color or printing: it opens where it was left, the first time in the middle of the main window, at the nearest place where it is whole
    when it would stand partly beside the screens, and in the middle of the main window again when its screen is gone. The frame of a window on Windows has borders that can't be seen and stand beside the screen when the window touches its edge, so they don't make it move. Import and Export of Preferences use it.
102. 2026-12-25, 7.1.100: a preview panel that follows its page (`followSection()`) is as wide as it is kept when its window opens straight on that page; it was 10 to 21 pixels wider until another page and back. While the window
    opens, the list of sections drops its room for a scroll bar, and the page gets wider. The panel took the width of the list beside it for the room without the panel, and then waited for a width of the splitter that never came.
    That room is now the splitter's width less what the window grew by.
103. 2026-12-25, 7.1.101: a list or a table on a page of a window with sections keeps Page Up and Page Down, as a dropdown and a number field do; they went to another section. At its end nothing happens: Qt then offers the key to what
    the list stands in, and there it stops (`CSectionKeys`). In the list of sections itself they still go through the sections, and other keys for the previous and the next section work from a list too.
104. 2026-12-25, 7.1.102: the themes High-contrast light, High-contrast dark and Custom (D-084). `contrast.h` calculates which text stands on which background, for the test of the built-in high contrast theme and to correct
    the texts of a table from elsewhere. There a background can lie behind several texts that pull it to different sides; those get one colour together, so that the correction comes to an end. In high contrast a selected row and an active tab get an outline
    (`paintSelectedOutline` in `theme_painter.cpp`), the arrows of dropdowns and submenus are drawn anew, and `messageIcon()` gives the message icons black signs.
105. 2026-12-25, 7.1.103: one import and one export for every program (D-085), with the reading of VS Code themes and the keeping of Custom, which came from Chrono Text. `ExportFile` keeps the whole JSON of a file it read, so what it doesn't know
    stays in it at a merge, and `write()` replaces the old file only when the new one is whole. `CWindowParts` does an import that counts at once in the window that is open, or in one that is made for a moment, so that the same code reads the values in both. When the
    settings can't be written, it puts the values in use back.
106. 2026-12-26, 7.1.104: the tick box "Preview" in the import from the File menu (D-086). The preview uses the calls of a real change of theme, with the former theme and colours of Custom in memory, and
    ends before Import does its work, so that an import is the same with it and without it.
107. 2026-12-26, 7.1.105: the tick box "Activate theme after import" (D-087). `take()` only takes over; `activate()` puts the themes in use after all parts, so that the settings of the same file can't
    replace them.
108. 2026-12-26, 7.1.106: moving stripes in a busy progress bar, and such a bar in "Installing update" (D-088). The second shade is reckoned from the two selection colours, so no theme needs a new role.
109. 2026-12-26, 7.1.107: the title bar of the import dialog names the file (D-089).
110. 2026-12-26, 7.1.108: Preferences and Keyboard Shortcuts have a fixed smallest size (D-090). `CSectionsWindow::fixSmallestSize()` also takes the smallest size away that Qt's own layout gives a window from what stands in it; otherwise the window
    would still grow with a longer text. The measuring of the pages in both windows is gone.
111. 2026-12-26, 7.1.109: shortcut files that come with a program (D-091). The window Keyboard Shortcuts has a remembered folder of its own only when the program names such a folder; without one everything is as before, except that the import dialog always shows for shortcuts.
112. 2026-12-27, 7.1.110: the import dialog names the program that shortcuts are of (D-092), with the name that the program gives, as for a theme.
113. 2026-12-27, 7.1.111: the windows where files are chosen are called "Import from..." and "Export to..." (D-093); the windows with the tick boxes keep their titles.
114. 2026-12-27, 7.1.112: the languages that the user defines are a part of the import and the export (D-094). They are taken last, after `activate()`, because they can bring colours for the theme that is in use then.
115. 2026-12-29, 7.1.113: a shortcut with Shift and a sign goes by its key, Ctrl+Shift+8, on the keyboard in use (D-095): `CKeyboardLayout`, with `pressed()`, `waysToWrite()`, `isSamePress()` and `corrected()` of `CKeyPairs`. Digits with and without Shift stay two keys on a French keyboard, where a digit needs Shift.
116. 2026-12-29, 7.1.114: `WindowPlace` asks the window itself for its frame. The widget keeps the answer of its last move; on X11, on a busy computer, the title bar's size came later, so a place one title bar too low was kept. `test_window_place_x11` tells the size late on purpose. On a French keyboard, where a digit needs Shift, `CKeyPairs::waysToWrite()` gives Ctrl+1 before Ctrl+Shift+1, as Qt does.
