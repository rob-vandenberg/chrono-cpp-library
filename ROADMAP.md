# Roadmap of Chrono Cpp Library

1. Done: the shared code, the update, Regional Formats, translations, exact scaling (1.0.0 to 2.2.11).
2. Done: the UI colour table and per-window colours (3.0.12).
3. In progress: the UI Theme Editor (from 3.1.13); its steps are 4 to 4.AX.
4. Done: the row repaint fault in row mode (3.1.34).
4.A. Done: six separate backgrounds, flat drawing, Reset Defaults, Undo and Redo, the Clicked item view and Ctrl+A (3.1.35).
4.B. Done: the Clicked item view names the element; the progress bar shows all its colours (3.1.36).
4.C. Done: the busy progress bar drawn by us (3.1.37).
4.D. Done: the disabled border, and sample message boxes that do not block (3.1.38).
4.E. Done: one click shows all the colours of a row, a tab or a menu bar item (3.1.39).
4.F. Done: the sample main window's tree is a fixed showcase (3.1.40).
4.G. Done: the editor's own colour picker, with #rrggbbaa and the new and old preview (3.1.41).
4.H. Done: a table row in the sample windows acts as a row (3.1.42).
4.I. Done: the file name in the editor's title, base colour patches in one column, Show code names and Show "follows …" (3.1.43).
4.J. Done: separate text colours for fields and for lists (3.1.44).
4.K. Done: flat grey rows, the header's own text colour and its alternate colours (3.1.45).
4.L. Done: colours per state for tick boxes and radio buttons, and the base colour Line, strong (3.1.46).
4.M. Done: a row for every part of a slider, enabled and disabled (3.1.47).
4.N. Done: text colours for the menu bar, and for menus and dropdown lists (3.1.48).
4.O. Done: colours for the title of a group and for pressed and disabled buttons; one layout for every section of the
     colour editor, names without punctuation, Help > About and the label "Theme" (3.1.49).
4.P. Done: UI theme files saved as JSON, and read as JSON, XML and the older kind (3.1.50).
4.Q. Done: seven shades and three gradients among the base colours (4.0.51).
4.R. Done: the follow colours chosen with a dropdown, and saved in the theme (4.0.52).
4.S. Done: the UI Theme Editor keeps Hue, Sat and Val; the choice HSV or RGB (4.0.53).
4.T. Done: a menu bar in the UI Theme Editor; windows that remember their place (4.0.54).
4.U. Done: Help > About... and F1 in the UI Theme Editor; the choice HSV or RGB above the file name (4.0.55).
4.V. Done: buttons for the two sample windows in the UI Theme Editor (4.0.56).
4.W. Done: the rows of the UI Theme Editor on two lines (4.0.57).
4.X. Done: "Sample text" before the colours of a row in the UI Theme Editor (4.0.58).
4.Y. Done: the usual margins of the group boxes in the UI Theme Editor (4.0.59).
4.Z. Done: the start script of the UI Theme Editor only starts it (4.0.60).
4.AA. Done: the menus of the sample windows stay open, and show one list of colours (4.0.61).
4.AB. Done: the Icon button, CIconButton, with nine colours and symbols as icons (4.0.62).
4.AC. Done: the icons switch with the background they stand on (4.0.63).
4.AD. Done: the symbols of an Icon button come from Noto Sans (4.0.64).
4.AE. Done: the button About box, and the colour of the row names in the UI Theme Editor (4.0.65).
4.AF. Done: the UI Theme Editor opens the last dark and the last light theme by itself (4.0.66).
4.AG. Done: the base colour Success, a button for each message colour, and a sample Preferences window that keeps its width (4.0.67).
4.AH. Done: the sample main window keeps its width, and a Preferences window with an open preview panel no longer grows (4.0.68).
4.AI. Done: the eight shades, and older UI theme files that keep their look with them (4.0.69).
4.AJ. Done: number boxes and editable dropdowns wholly in the field background (4.0.70).
4.AK. Done: seven shades, without Prominent, and text boxes of several lines in the field background (4.0.71).
4.AL. Done: new built-in themes, older files keep their look, and the border of text boxes of several lines (5.0.72).
4.AM. Done: the sections of the UI Theme Editor in a new order, and a divider in the list of a sections window (5.0.73).
4.AN. Done: the darker list of sections in the built-in dark theme (5.0.74).
4.AO. Done: the dialog box and the dialog window, CDialogBox and CDialogWindow (5.1.75).
4.AP. Done: a dialog box for each step of the update (5.1.76).
4.AQ. Done: File > Load built-in theme in the UI Theme Editor (5.1.77).
4.AR. Done: a letter alone clicks no button in a dialog box with fields (5.1.78).
4.AS. Done: our own modal, windows with fields, and a refusal of a drop that the sender is told (5.1.79, 5.1.80).
4.AS.1. Done: every document read against the code (5.1.81).
4.AT. Done: CPreferencesWindow, the width and the titles of the dialog boxes, no minimize button under KWin on X11 (6.0.82).
4.AU. Done: names and places of files that say what they are (7.0.83).
4.AV. Done: no colour of the interface in the code, colours of applications in UI theme files, and a colour picker that remembers its custom
     colours (7.0.84).
4.AW. Done: "Load library theme", the new name of "Load built-in theme", and "Load application theme..." in the menu File of the UI Theme Editor (7.0.89).
4.AX. Done: the window is called Preferences, messages in the space above the buttons of a window with fields, and icons with words of a program's own
     (7.0.85).
4.AY. Done: one import and one export for every Chrono program (7.1.103).
4.AZ. Done: a tick box "Preview" in the import from the File menu (7.1.104).
4.BA. Done: a tick box "Activate theme after import" there (7.1.105).
4.BB. Done: moving stripes in a busy progress bar, and such a bar while an update is installed (7.1.106).
4.BC. Done: the title bar of the import dialog names the file (7.1.107).
4.BD. Done: Preferences and Keyboard Shortcuts have a fixed smallest size (7.1.108).
4.BE. Done: shortcut files that come with a program (7.1.109).
4.BF. Done: the import dialog names the program that shortcuts are of (7.1.110).
4.BG. Done: the windows for files are called "Import from..." and "Export to..." (7.1.111).
4.BH. Done: the languages that the user defines are a part of the import and the export (7.1.112).
5. Waiting for the owner: column resizing in the sample lists, which the owner reports not working.
6. Later: the Windows twin of the library, set up together with Chrono Text's. The library builds on Windows, and all its tests run
   there since 7.0.94 (README.md, "Windows").
7. Done: Chrono Text takes the library, the UI theme feature included, with FetchContent.
8. The rule for symbols in Icon buttons: a symbol the library colours comes from Noto Sans; a coloured symbol is the program's own
   choice and depends on the computer (D-056).
