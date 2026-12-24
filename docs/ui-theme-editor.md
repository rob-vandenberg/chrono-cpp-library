# UI Theme Editor

The UI Theme Editor is a program of the library for making UI themes: the colours of every window of a Chrono
program. It opens three windows at once:

1. **A sample main window**, with every element a Chrono program's main window has: the menu bar with tick marks and
   separators, a right-click menu (on the list), tooltips, a toolbar with text, icon and toggle buttons, a field with
   a grey placeholder, dropdowns (one disabled) and a search field, tabs with small buttons beside them, a list with
   a sortable header, group rows, a selected row and grey rows, scroll bars, the preview panel, and a status bar
   with text, alarm text, the progress bar and the resize grip. Four buttons open a warning, question, information
   and error message box.
2. **A sample Preferences window**, with groups, buttons (the "New" button with its dropdown arrow, a disabled button,
   the Icon button "⁝"), fields, number fields, dropdowns, sliders with the larger tick mark, round buttons, tick boxes,
   keyboard shortcut buttons in the key dialog's orange and red, colour buttons, a list with tick boxes and bold group
   rows beside its preview panel, below a divider the pages General, Regional formats and Keyboard shortcuts of a program (D-069), the Settings search, OK, Cancel and a disabled Apply, and disabled controls.
3. **The colour editor**: the colour groups on the left, their colours on the right. Every change shows at once in
   the two sample windows. The colour editor itself keeps readable colours, whatever is being edited.

Both samples show their list with the library's [preview panel](preview-panel.md): a splitter bar with grip dots,
and the handle bar right of the list, whose arrow points right while the panel is closed and left while it is open.
In the sample main window the round (i) "Details" on the tab bar and View > Show details open and close it too.

The icons of the samples have a dark and a light version, and switch with the background they stand on: at the switch between
Dark and Light, Open, Undo, Redo or Reset defaults, and when you change that one colour. The icons of the editor's own windows
follow the editor's own colours in the same way (D-055).

The colour editor has a menu bar (D-047). The keys work in its window only, and an item that can do nothing now is grey:

| Menu | Items |
|---|---|
| File | Open... (Ctrl+O), Load library theme, Load application theme..., Save (Ctrl+S), Save as... (Ctrl+Shift+S), Factory reset, Quit (Ctrl+Q) |
| Edit | Undo (Ctrl+Z), Redo (Ctrl+Y), Tick all (Ctrl+A), Untick all (Ctrl+Shift+A), Reset defaults, Preferences |
| View | Main window, Preferences window |
| Help | About... (F1) |

**View** brings back a sample window that was closed, or brings it to the front; so do the buttons **Main window** and
**Preferences window** above the section (D-049). The button **About box** beside them opens the sample About box, or brings it back,
and leaves the sample main window as it is (D-057). **Preferences** and the cogwheel open the
editor's settings. **Factory reset** is the one of those settings, with the same warning. Closing the colour editor closes
the program; with changes not saved it first asks "Save the changes to the UI theme?" (OK, Discard, Cancel), and Cancel
keeps it open. **About...** opens the About window of the editor, in the editor's own colours (D-048), where and as large as it was left (D-070).

At the first start the colour editor opens at the left of the screen, the sample Preferences window at the top right,
and the sample main window in front of it, lower and further left. Each of the three windows keeps its size and place
for the next start. The colour picker keeps its place, and the Open and Save windows each their place and size. On Wayland the editor runs through Xwayland: native Wayland lets no program place its own windows,
so the first layout and the kept places would be lost. On X11 nothing changes; a platform chosen with
`QT_QPA_PLATFORM` is kept.

## Click to find a colour

Click any element of a sample window: the colour editor highlights all the colours that element uses. It opens the
group that holds most of them and scrolls to them; the other groups that hold some are bold in the list. The click
still does what it always does: a button still opens its message box, a tab still switches.

The editor then shows one view, "Clicked item: " with what was clicked, e.g. "Clicked item: Progress bar": every
colour the element uses, in blocks in the order of the list,
each under the name of its box. No group in the list is current then; the groups involved are bold. A click on a group in the list shows that group again. A progress bar
shows all its colours wherever it is clicked (frame, empty part, filled part, and the text over each); only the part
clicked is framed.

The sample message boxes (Dialogs menu, and the message buttons of the sample main window) do not block: the editor
and both sample windows stay usable, and a click on any part of a box shows its colours. Their buttons, Esc and Enter
leave the box open; only the close button of its title bar closes it, and it closes with the sample main window. One
box of each kind can be open; choosing it again brings it to the front. The title bar is drawn by the desktop, so a
click there finds nothing. **Help > About** of the sample main window opens the library's About window in the same way,
about the editor itself (D-038); F1 does it too. Opened with the button **About box**, it stands on its own: it stays open when the
sample main window is closed or minimised, and closes with the colour editor (D-057). The editor's own dialogs (Open, Save, its questions and the colour picker) block as usual.

The tree of the sample main window is a fixed showcase: 192.0.2.20 is always the blue focused row, 192.0.2.30 to
192.0.2.32 and 192.0.2.34 are selected (grey), 192.0.2.33 between them is not. Clicks and keys change nothing in it:
no selection, focus, open or closed group or sort order; the mouse still shows Hover. Its rows end two rows above the
bottom of the list, so a click on the empty background below them shows the list's background.

The "Open ports" table in the preview panel selects whole rows, one at a time, like the lists. A click on it shows
all the colours of the row as "Table row", with the state after the click framed (D-031).

A click on a colour patch opens the editor's own colour picker (D-030). Its parts are those of the usual Qt colour
picker: basic and custom colours, Pick Screen Color, the hue and saturation field with the value strip, the number
fields and the HTML field. The HTML field takes the theme files' codes: #rrggbbaa, #rrggbb or #rgb, with or without
"#"; a complete code shows at once, and Enter puts back the code of the colour shown without closing the picker. The
preview box shows the new colour in its top half and the old one in its bottom half, over a checkerboard; a click on
the bottom half puts the old colour back. The custom colours keep their alpha and are remembered across starts (D-078). Every change
shows at once in the editor and the sample windows; Cancel, Esc and the close button put the old colour back.

One click on a row of a list, tree or table shows every colour a row can have: its background (and alternate or
group row), text, Hover, Selected and Selection, and the tick box where it has one. The frame goes on the
state the row has after the click, so the answer never depends on which window had the focus before. A tab shows Tab
and Selected tab with Selected tab framed.

A disabled button or dropdown has a background, a text and a border of its own, the row "Button disabled" (D-042);
disabled fields, number boxes and tick boxes keep their own border.

A click on the menu bar, on its empty part, in a menu or in the opened list of a dropdown shows one list of all their
colours: Main menu, Menu dropdown and both disabled ones, Selection, the hover colour, the separator and the icons (D-053).

The section **Keys and colours** of the sample Preferences window has a button for each message colour: Information, Question,
Success, Warning and Critical. A click on one shows its base colour at the top of the view, to be changed there, and below it the rows
of the button (D-059). No role follows Success at first; any row can.

Below its four sections of samples a divider, and then **General**, **Regional formats** and **Keyboard shortcuts**: the library's own pages, as programs
have them. What you set there is kept nowhere and changes nothing in the editor or on the computer. A click on the divider shows Window separator (D-069).

The sample Preferences window keeps its width and place when its section Services, with the preview panel, is opened or left, and when the
panel is opened or closed. The sample main window does the same with its preview panel, on both tabs (D-060).

## Menus that stay open

What is open in a sample window stays open while you work in the editor, so every change shows in it at once: a menu with
its submenu, the right-click menu of the list, the menu of a button, the list of a dropdown (D-053). It closes by a click
elsewhere in a sample window, a second click on what opened it, Esc in the sample window, opening another one, or closing
the window. An item that does nothing in the sample leaves the menu open. It moves along with its window, and lies above
that window, not above the editor.

## How to start it

From the library's folder:

```bash
./run-ui-theme-editor.sh
```

It starts the editor on the side in use the last time, the first time on Dark; `./run-ui-theme-editor.sh --light` starts on Light. It never builds
anything (D-052): when the editor has not been built yet, it says so. A developer builds it first, also after a change of
the code:

```bash
cmake -S . -B build -G Ninja && cmake --build build
```

## How to make and save a UI theme

1. Choose **Dark** or **Light** at the top of the colour editor. Each keeps its own colours while the editor is open;
   the switch shows the other one in the samples.
2. **Base colours** come first: the 27 colours the theme is made of, in the groups Shades, Gradients, Lines, Text,
   Messages, Links and Accent (D-044). The shades are Shadow, Secluded, Subdued, Background, Neutral, Featured and
   Highlight (D-062, D-064). At first, Secluded is for fields and lists, Subdued for the inside of radio buttons and checkboxes, Background for the
   window and its parts, and Neutral for menus and tabs. A gradient has its top and its bottom on one row. Click a colour to
   choose another one. Every role made from it follows. The colour patches of all groups stand in one column.
3. Every other group holds **roles**: what an element on screen is painted with. Each element has a box, and each of its
   states a row with its colours, two side by side being a gradient (D-039): click a patch to choose its colour, and the
   samples change at once. Every text shows "Sample text" in its
   colour on the background it sits on. The patches stand under **Foreground**, **Background** and **Border**, and
   each caption ends with the role's name in the code, e.g. "Tooltip (TooltipText, TooltipBackground)". Hover the
   sample windows to see the hover colours.
4. **File > Save** writes the UI theme at once to the file it was opened from or last saved to. The first time it asks for a
   file, as **Save as...** does: a `.json` file; a name without `.json` gets it. **Open...** reads one back, also from an
   `.xml` file or an older `.ini` file. Such a file is never written over: saving makes a `.json` file, and asks first when
   that one is already there. Open... asks about changes not saved to the theme it would replace. It starts in the last
   folder used. Both windows have a choice between HSV and RGB, see below.
5. **Edit > Reset defaults** goes back to the theme as last opened or saved, or to the built-in theme, with the HSV numbers of its file (D-066). It is greyed
   out while nothing has changed. With changes it first asks "Save the changes to the UI theme before it goes back to
   its defaults?": OK saves first, Discard resets, Cancel does nothing. After it the theme counts as saved, and Undo
   takes it back.
6. **Undo and Redo**: Ctrl+Z undoes a change, Ctrl+Y or Ctrl+Shift+Z redoes it, up to 10 steps. Dark and Light each
   keep their own history; Save keeps it, Open starts a fresh one. Back at the saved state, nothing needs saving.
7. **Ctrl+A** ticks every box in the view shown, each role keeping the colour it showed; **Ctrl+Shift+A** unticks
   them. Each is one Undo step. In the base colours they do nothing.

A row takes two lines (D-050, D-051): the tick box and the name, and below them "Sample text" for a text and one control per
colour, in the columns Foreground, Background and Border. Unticked, that is a dropdown with a patch and the name of the base colour
it follows (D-045); ticked, the patch with its own colour, in the same place. The list of a dropdown has the base colours in
the groups of the section Base colours. A gradient has one dropdown, with Gradient, Gradient pressed and Gradient disabled;
only buttons and column headers have it. A choice shows at once, and is one step of Undo. The mouse wheel scrolls the
page, also over a dropdown. Dark and Light each have their own choices.

**File > Load library theme** puts the built-in theme of the side in use, dark or light, in place of the one shown (D-072). The other side
stays as it is. With changes not saved it first asks "Save the changes to the UI theme?", as Open... does. The theme then belongs to no
file: it counts as saved, Undo starts afresh, and the file that was open is not changed. While a theme belongs to no file, Save and
Save as... open with an empty file name, also when the question about changes leads there; Cancel there stops the whole action.

The title bar names the file of the theme being edited, e.g. "my-dark-ui-theme.json - UI Theme Editor". For
the theme of an application its name follows, "ui-theme-dark.json (Chrono Text) - UI Theme Editor", and for the library's theme "ui-theme-dark.json (Library) - UI Theme
Editor"; the same for light (D-083). Dark and Light each remember
their own file: Open and Save set it.

## The theme of an application

**File > Load application theme...** opens the colours that only one application has (D-082). Choose the root folder of the application. Its two
UI theme files always stand in the same place below it, and nothing is searched:

```
src/ui-themes/ui-theme-dark.json
src/ui-themes/ui-theme-light.json
```

1. Both are loaded, and **Dark** and **Light** switch between them. Changes not saved are asked about first, those of both sides.
2. The list on the left gets a section with the name of the application, such as "Chrono Text", with a row for each of its colours. A row works as every
   other one: ticked it has a colour of its own, unticked it follows a base colour. A colour that is unticked for the first time follows the base colour that
   looks most like it.
3. The library's own colours are shown too, those of the library's theme, but gray: they can't be changed here. The line below the sections is away then.
   In the section of the application it doesn't speak of the sample windows, because they don't show its colours.
4. **Save** writes both files, and of each only the values that changed; all other text in them stays as it is. **Save as...** is gray.
5. **Load library theme** and **Open...** end it: the section goes. The side that isn't loaded then is as it was at the start of the editor: its last file comes
   back at the first switch to it.
6. When one of the two files isn't there, a message says so: the application may not have been converted yet. A damaged file is told as Open... does. In both
   cases the theme on screen stays.
7. A UI theme file has no HSV numbers for the colours of applications. While they are open the editor keeps the numbers you entered; after loading they are
   calculated from the colour.

## The last dark and the last light theme

The editor remembers, across starts, the last dark and the last light theme file that was opened or saved, and the side in use
(D-058).

1. It starts on that side, with that file loaded. The first switch to the other side loads the last file of that side. After that
   both sides stay in memory: a switch asks nothing, and keeps changes not saved and Undo.
2. A side that never had a file shows the Open window at once. A file that is gone, cannot be read, or holds a theme of the other
   kind now, is told first, with the reason. Cancel gives the built-in theme; the file stays remembered for the next start.
3. Loading by itself asks nothing: it takes the table of the setting **Color space**, or the RGB table when the file has no
   HSV table. It is no change: there is nothing to save or undo.
4. **Load library theme** and **Load application theme...** do not change what is remembered: the file of before comes back at the next start. Once the built-in theme is
   saved, the saved file is the one that comes back (D-072).
5. **Factory reset** forgets both files and the side. Exported settings do not hold them.

The editor's own Preferences window (the cogwheel) has a group **Colour editor** on its General page, with the tick box **Show code
names**, ticked at first and kept with the editor's settings: the code names after each role's name. A long name wraps.
Without them, resting the mouse on the name shows them in a tooltip, and a click on that tooltip copies them, exactly as
shown, to the clipboard.

The tick box applies to every section at once, the Clicked item view included, and is kept, put back or restored like the
page's other settings (D-032).

Below them is the switch **Color space**: HSV or RGB (D-046). See the next section.

## HSV or RGB

1. **HSV**, the first setting: the Hue, Sat and Val entered for a colour are kept, and red, green and blue are calculated
   from them. The colour picker opens on exactly those numbers, also after saving, loading and starting again, and
   changing Val leaves Hue and Sat alone. A colour entered as HTML, as red, green and blue, or picked from a grid or the
   screen keeps exactly that colour; the boxes show its Hue, Sat and Val in whole numbers.
2. **RGB**: red, green and blue are kept, and Hue, Sat and Val are calculated from them. They can come back different for
   a dark colour.
3. **Open...** has the line "Color space:" above "File name:": the table of the file that counts, HSV or RGB. A click on a file shows in which
   color space it was saved. The editor asks before it opens a file in the other one, and before it loads the RGB table of
   a file that has no HSV table.
4. **Save as...** has the same line in the same place: what the file says it was saved in. Save uses the color space you work in. Both tables are written, whatever it is, and
   the theme on screen does not change. The editor asks when it is not the color space you work in.

## The rows of the sections

The sections, in the order of the list on the left, after Base colours: Window; Settings group; Text; Links; Selection and focus; Buttons;
Icon buttons; Fields; Lists; Menus and tooltips; Scroll bars; Sliders; Radio buttons, checkboxes; Keys; Frames (D-069).

The name of a ticked row, which has its own colours, is in the editor's own colour Text; that of an unticked row, which follows its
base colours, in Text muted (D-057).

The text of fields and the text of lists are separate roles: in the section **Fields** on the row **Field** (FieldText:
fields, number boxes and text boxes), and in the section **Lists** on the row **List row** (ListText: lists, trees and tables). Both follow Text
until one is ticked; an older UI theme file whose "text in fields and lists" had a colour of its own gives that colour
to both (D-033).

The section **Lists** has a box **List** and a box **List header**, which has three rows: **Header** (its text and the two colours of the gradient behind it),
**Header alternate** (the same for a part of a header that is switched on, such as the expand and collapse button of the
sample lists after a click) and **Header border**. Each has one tick box for the whole row. Unticked, both follow Text and the
gradient of the base colours (D-034).

The section **Radio buttons, checkboxes** has a box for each, with a row for each state: Not selected, Selected, Not selected disabled and
Selected disabled for radio buttons, and Not ticked, Ticked, Not ticked disabled and Ticked disabled for tick boxes. Foreground is the dot or the tick, Background the inside.
A partly ticked box has the colours of Ticked. Unticked, the borders follow the base colour **Line strong** (D-035).

The section **Sliders** has a box **Slider** with a row for each part: Slider (Foreground is the filled part, Background the groove), Slider
handle (with its border), Slider tick marks and Slider tick marks alternate, the one larger mark a slider can have. The
box **Slider disabled** has the same four for a disabled slider; unticked, each follows the same base colour as its enabled row (D-036, D-045).

The section **Buttons** has the rows Button, Button pressed and Button disabled (D-042), and a box **Glyphs** with one row: the colour
of the icons and symbols that have none of their own (the role Icon). The section **Icon buttons** is for the Icon button, a small round button with an icon or a
symbol: Icon button, Icon button active (pressed or switched on) and Icon button hover, each with an icon, a background and
a border (D-054). The sample main window has five right of its tabs: Play and a padlock, switched by a click, a printer, the
(i) and the menu "⁝". A click on one shows all nine colours; framed is what it shows then: hover, and for one that is
switched on the border of active. A coloured symbol, as the padlock and the printer, and an icon as the (i) keep their own colours.
The section **Settings group** has the row Group title, the colour of the titles of group boxes and of the headings in a
Preferences window (D-041).

The section **Menus and tooltips** has, after Tooltip, **Main menu** (the menu bar: its text and background), **Main menu
disabled**, **Menu dropdown** (every menu, right-click menu and opened dropdown list: text and background) and **Menu
dropdown disabled**. The disabled rows are only a text, shown on the background of their bar or menu (D-037).

The six backgrounds are separate roles: Field background (fields, number boxes and editable dropdowns, each as a whole (D-063), and text boxes of several lines (D-065)), List row
background (lists), Sidebar background (the list of sections), Preview background (the preview panel), the background of
Main menu and Group background (the settings groups).

## The UI theme file

A UI theme file is a JSON file. Its UI theme is in a section of its own, so the same file can hold other sections, such as
an editor theme, which a save keeps:

```json
{
    "ui-theme": {
        "applications": {
            "chrono-text": {
                "found": "success",
                "toolbar_red": "#ff7b7b"
            }
        },
        "base": {
            "accent": "#3daee9",
            "secluded": "#1a1c1f"
        },
        "color-space": "hsv",
        "follow": {
            "tab": "neutral"
        },
        "own": {
            "focus_ring": "#ff0000",
            "icon_button_hover_background": "#aabbcc80"
        },
        "hsv": {
            "base": {
                "accent": "200.6, 188.2, 233",
                "secluded": "216, 41, 31"
            },
            "own": {
                "focus_ring": "0, 255, 255"
            }
        },
        "program": "Chrono UI Theme Editor",
        "theme": "dark",
        "version": "7.0.84"
    }
}
```

1. `program` and `version` name the program that saved it; `theme` says dark or light.
2. `base` holds the base colours, `own` the colours roles were given alone; every other role follows its base colour.
   `follow` says which base colour each role follows; a save writes every one, and a role left out has the standard one.
   A base colour left out is that of the built-in theme of 4.0.71, whatever the built-in themes are now (D-066).
   `applications` holds the colours that only one application has, by its name, each a colour or the base colour it follows; it is there only when the theme gives one (D-077).
   A file from before 7.0.84 has them in `group`, as `"chrono-text/found"`.
3. A colour is `#rrggbb`, or `#rrggbbaa` with its opacity last. The names stand in alphabetical order.
4. `hsv` and `color-space` are for the UI Theme Editor alone, which always writes them; the library leaves them alone, and
   they may be missing (D-046). `hsv` has the same colours as `base` and `own`: Hue 0 to 359, Sat and Val 0 to 255, and the
   alpha as a fourth number when the colour is partly see-through. An editor from before 4.0.53 leaves both out when it
   saves.
5. A file from before 4.0.62 has `circle_background` and `circle_border` in place of the nine colours of the Icon button. The
   first is the background and the border of hover, the second the border of active. Its other backgrounds and its normal
   border take what the window background of the file has, so the theme looks as before (D-054).
6. A file written by hand names `secluded` too, so that its shades are read with the names of today. A file from before 4.0.69 has other
   names for the shades. It is such a file when neither `base` nor `follow` names `secluded`; the
   whole file, `hsv` included, is then read with the older names: `subdued` is now `secluded`, `neutral` is `background` and `present` is
   `neutral`. It keeps its look: what followed `emphasized`, which is gone, gets that colour as its own, and the inside of radio buttons and
   checkboxes follows `secluded`. The new `subdued` is halfway between `secluded` and `background`. The file itself changes only when it is
   saved (D-062). A program with a library from before 4.0.69 refuses a file saved by a later one.
   A file from before 4.0.71 can name `prominent`, a shade that is gone. What followed it gets that colour as its own, and follows `featured`
   when its box is unticked; a file in which nothing follows it gets no own colours (D-064).
   A file from before 4.0.51 has the base colours `surface`, `background` and `raised`, now `secluded`, `background` and
   `neutral`. It keeps its look: what follows another colour now gets the colour it had as its own (D-044).
7. A file from before 4.0.52 has no `follow`. It keeps its look: a colour that showed the own colour of another row gets
   that colour as its own (D-045).
8. Names the library does not know are left alone, so a file from a later version still loads. A damaged file or a wrong
   value, such as a base colour in `follow` that does not exist or a gradient where none belongs, is refused with a message, and the theme on screen stays as it was.

Two other formats are read, never written; the content of a file says which it is, not its name (D-043).

XML, where `<ui-theme>` may also be the outermost element:

```xml
<chrono-themes>
    <ui-theme program="Chrono UI Theme Editor" version="4.0.69" theme="dark">
        <base name="accent" colour="#3daee9"/>
        <base name="secluded" colour="#1a1c1f"/>
        <own name="focus_ring" colour="#ff0000"/>
        <follow name="tab" base="neutral"/>
        <group name="chrono-text/found" colour="#00ff00"/>
    </ui-theme>
</chrono-themes>
```

And the `.ini` files saved before 3.1.50: a section `[ui-theme]` with lines as `base.accent = #3daee9`,
`own.focus_ring = #ff0000` and `group.chrono-text/found = #00ff00`. Older ones also have `role.<name>`, a role as a colour or as
a base colour and a percentage.

The library's own dark and light themes are such files: `src/ui-themes/ui-theme-dark.json` and `src/ui-themes/ui-theme-light.json`. A
program reads a file with `loadUiTheme` and shows it with `useColours` ([look and scaling](look-and-scaling.md)).

## Its classes

The editor is in `ui-theme-editor/`, a program of its own built from the library's parts:

```
QWidget
├── ColourEditorWindow                 the colour editor, with its menu bar
├── FollowPicker (a QComboBox)          the dropdown with the base colour a colour follows
├── ThemeFileDialog (a QFileDialog)    the Open and Save windows, with the choice HSV or RGB
├── SamplePreviewPanel                 the content of the preview panel
├── ColourPicker (a QDialog)           the editor's own colour picker, with ColourGrid, HueSaturationField, ValueStrip,
│                                      ColourPreview and ColourCodeField (the HTML field, a QLineEdit)
├── CodeNameTip (a QLabel)             the tooltip with a code name, which a click copies
├── RoleText                           a line of text in the colour of one role
└── QAbstractButton
    └── HeaderToggle                   expand or collapse every group, at the left end of a list header
QMainWindow
└── SampleMainWindow
CSectionsWindow
└── SampleSettingsWindow
QHeaderView
└── ToggleHeader                       a list header with HeaderToggle at its left end
QTreeWidget
└── SampleTree                         the sample lists, with SampleRowsDelegate for group rows and grey rows
CGeneralSection
└── EditorGeneralSection               the General page of the editor's settings, for EditorGeneral (a CGeneralProgram)
ColourTable
└── EditedTheme                        the theme being edited, with its HSV numbers
QObject
├── ScreenColourPicking                Pick Screen Color
├── SampleMenus                        keeps the open menus and lists of the samples open
└── ClickToFind                        watches the clicks in the samples and shows their colours in the colour editor
```

`editor_colours.cpp` gives the colours that only the editor has, from `ui-theme-editor/ui-themes/`; `colour_names.cpp` holds the names the colour editor shows, `role_layout.cpp` its sections, boxes and rows; `sample_program_pages.cpp` the pages General, Regional formats and Keyboard shortcuts of the sample Preferences window; `sample_dialog.h` (`SampleDialog`)
makes a dialog of the library a sample, for the message boxes and `sample_about.cpp`; `element_roles.cpp` which colours each kind of
element uses (an element that paints itself names its own with `giveColourRoles`); `last_themes.cpp` (`LastThemes`) the files and the side remembered; `window_layout.cpp` the first
layout of the three windows; `qt_arguments.cpp` gives Qt `-nograb`; `qt_platform.cpp` chooses Xwayland on Wayland. `test_ui_theme_editor` checks that every role
shows in the sample windows, that the colour editor keeps its own colours, that Open, Save and the switch reach
the samples, that Qt gets `-nograb`, the Xwayland choice, the preview panel's switch and widening, the menu
bar, closing and the question about unsaved changes, that a click shows the colours of the element while the element keeps working,
and the first layout with the kept sizes and places. It runs on a test screen of 1920 by 1080 pixels
(`tests/screen_1920x1080_without_title_bars.json`).
