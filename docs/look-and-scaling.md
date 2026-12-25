# Look and scaling

Everything in `src/chrono/look/`, in namespace `chrono`.

1. **The colour table** (`colour_table.h`): `ColourTable`, the same in every Chrono program, with a dark
   (`ColourTable::dark()`), a light (`ColourTable::light()`) and two high contrast (`ColourTable::highContrastDark()`, `ColourTable::highContrastLight()`) tables, read from the UI theme files
   `src/ui-themes/ui-theme-dark.json`, `ui-theme-light.json`, `ui-theme-high-contrast-dark.json` and `ui-theme-high-contrast-light.json` built into the library. Each has links of its own.
   **To replace the built-in themes**: put two files saved by the UI Theme Editor in their place and raise the version. Nothing else changes:
   the tests read the colours from the themes. The two files `ui-theme-dark-4.0.71.json` and `ui-theme-light-4.0.71.json` beside them never change: every UI theme file is read onto
   them, so older files keep their look (D-066).
   1. 27 base colours (`BaseColour`): shadow; the shades secluded, subdued, background, neutral, featured and
      highlight (D-062, D-064); gradient_top, gradient_bottom, gradient_pressed_top, gradient_pressed_bottom, gradient_disabled_top and
      gradient_disabled_bottom, only for buttons and column headers (D-044); line_soft, line, line_strong, text_disabled, text_muted, text, accent, link, visited, warning, critical, information,
      question, success.
   2. 109 roles (`ColourRole`): window, toolbar and tabs, settings group, text, selection and focus, button, Icon button, field and list,
      list header, tooltip and menu, scroll bar, slider, radio buttons and checkboxes, icons, messages, keys, and
      frames. Each
      role follows a base colour, exactly as it is, or has a colour of its own (D-016).
   3. `setFollowed(role, base)` links a role to another base colour in this table alone; `followed(role)` gives the link.
      A role with a gradient follows a gradient and nothing else does (D-045). `baseOf(role)` is the standard link, for a role a UI theme file gives none.
      `setBase` changes a base colour and every role that follows it; `setColour(role, colour)` changes that role alone, and an
      invalid colour makes it follow its base colour again.
   4. **An application's own colours** (D-077) come from two UI theme files of its own, always `src/ui-themes/ui-theme-dark.json` and
      `src/ui-themes/ui-theme-light.json` below its root folder (D-082), never from the code. In its `main()`, before the first window: `chrono::useApplicationColours(darkPath, lightPath)`. It reads them with
      `coloursOf(widget).colour("chrono-text", "toolbar_red")`. In the files each is a colour, or the name of the base colour that it follows:

      ```json
      {
          "ui-theme": {
              "theme": "dark",
              "applications": {
                  "chrono-text": { "toolbar_red": "#ff7b7b", "toolbar_accent": "accent" }
              }
          }
      }
      ```

      Both files name the same colours. A UI theme that names one itself wins, and saving a theme keeps what it gives to every application,
      also to the ones the program that saves it knows nothing of. The library's `tests/colours_in_code.h` finds the colours that are still
      written in code, for a test of the application.
      An application with colours of its own for high contrast gives two more files: `useApplicationColours(darkPath, lightPath, highContrastDarkPath, highContrastLightPath)`; without them those of dark and light count there.
      In high contrast `ScaledStyle` draws an outline in the accent colour around a selected row and an active tab, clear arrows in dropdowns and submenus, and `messageIcon()` (`toolbar_icon.h`) message icons with a dark sign.
   5. `palette()` and `menuPalette()` are the Qt palettes of a window and of its menus and dropdown lists;
      `lightPalette()` and `darkPalette()` in `theme.h` are those of the two tables.
2. **The theme** (`theme.h`): `useTheme(Theme)` shows a theme: it gives the program's style (`ScaledStyle`) the
   theme's table, every window its palette, and every menu and dropdown list the menu background and text, all from the same
   table. A program calls it at the start, when the user chooses another theme, and, with `Theme::System`, when the
   desktop switches (`QStyleHints::colorSchemeChanged`). `useColours(table)` does the same for any table, such as
   one read from a UI theme file with `loadUiTheme` (`ui_theme_file.h`); `saveUiTheme` writes one
   ([UI Theme Editor](ui-theme-editor.md)).
   1. `Theme::HighContrast` is light text on black for people who see little (D-084): every text has a contrast of at least 7:1 with what is behind it,
      which `tests/test_contrast.cpp` calculates over all roles, and the focus has a line of 2 pixels.
   2. `Theme::Custom` shows the colours a program took from elsewhere and gave with `setCustomColours(table)`; without them it is as `System`. `CCustomUiTheme`
      (`c_custom_ui_theme.h`) does that and keeps the file of them. `isDark(theme)` says what a choice comes to now, for the icons and for a theme of the program's own.
   3. `contrast.h`: `contrast(a, b)`, `textsOnBackgrounds()` (which text stands on which backgrounds) and `makeTextsReadable(table, least)`, which corrects
      the texts of a table from elsewhere.
3. **Per-window colours** (`window_colours.h`): every `ScaledStyle` holds its own table (`colours()`,
   `setColours()`). `giveOwnColours(window, table)` gives a window a style of its own with that table, for the window,
   its palette, its menus and dropdown lists, and its children, also those added later; a change of theme leaves it
   alone. `coloursOf(widget)` is the table a widget is painted with: use it for every colour a program paints itself.
4. **Their painting** (`theme_painter.h`): buttons, fields, frames, column headers, sliders and scroll bars in the
   colours of the table it is given. A text box of several lines has the border and the focus outline of a field (D-067). `ScaledStyle` calls it with its own table.
5. **UI scaling** (`program_scale.h`, `scaled_sizes.h`, `scaled_style.h`): `setProgramScale(percent)` sets the scaling;
   `scaledSize(size)` gives a size at 100% at the scaling in use; `whenScaled(owner, apply)` runs `apply` now and at
   every change. `scaled_sizes.h` has the setters for margins, spacing, widths and icon sizes at 100%. `ScaledStyle`
   wraps Fusion and scales everything it draws: a program sets it with `QApplication::setStyle()`.
6. **Exact font sizes** (`exact_font.h`): fonts whose size at a scaling is exact, also in small steps; it uses the
   library's Noto Sans fonts.
7. **Windows** (`window_place.h`, `window_centring.h`): a window keeps its size and place (`WindowPlace`; a place kept
   the old way as Qt's geometry is taken over with `takeOverGeometry`); `centreOnMainWindow` puts a window in
   the middle of its main window, and `mainWindowOf` finds the main application window (D-070). A dialog box is a
   [`CDialogBox`](dialog-box.md), a window on `QDialog` a [`CDialogWindow`](dialog-window.md).
8. **Icons** (`toolbar_icon.h`): `toolbarIcon(name)` is the program's `:/art/icons-dark|light/<name>.svg` for the
   theme in use, or the library's own of that name.
   An icon for a place on a widget is `toolbarIconFor(widget, ColourRole::ToolbarBackground, name)`: it chooses its dark or light
   version by that background in the colours of the widget's own window, each time it is painted, so it needs no new icon after
   a change (D-055). The standard icons of buttons and file windows, and those of the Preferences window, are of that kind.
9. **The one call** (`library_look.h`): `useLibraryLook()` hands all of this to the windows, the dialog boxes and the
   pop-up placement, and sets the program font.
10. **Alt underlines** (`underlined_letters.h`): `UnderlinedLetters::follow()`, once, shows the underlined letters of
   buttons, boxes and labels in the window in use while Alt is held, and hides them otherwise.
11. **Indented menu items** (`indented_menu_style.h`): `indentMenuItem(action, level)` indents a menu item by levels.
12. **The rule of scaling: a photocopier.** The program at a scale is the program at 100%, copied larger or smaller
    as a whole. What fits at 100% fits at every scale. Every window except the main window keeps its size at 100% and
    is shown at that size times the scale; its content scales with it, in proportion, so it never needs more room.
13. **Rows of lists and trees** (`ScaledStyle::rowSize`). A row is as wide as its words in the real font, which it is
    drawn in. Its height is not the line height of that font: the real font is the nearest size there is, often
    taller than the exact one, so rows that take its line height grow faster than the window around them.
    1. In a list (`QListView` in list mode, rows of their own size) every row ends where it ends exactly, rounded
       down: row r (from 0) is `floor((r + 1) × h × s) − floor(r × h × s)`, with h the row's height at 100% and s the
       scale. At 105% rows of 18 become 18, 19, 19, ... Together they are the rows at 100% scaled, rounded down, so a
       list is never taller than exactly in proportion, and has no scroll bar at any scale where it has none at 100%.
       The place counts the rows above as high as this one, so this is exact for rows of one height, as in the
       Preferences window; where rows differ in height, each is still its height scaled, within one pixel.
    2. In a tree, and in a list whose rows all have one size, a row is its height at 100% scaled once,
       `scaledSize(h)`, like every other control. A row of a tree does not know its place from the top (Qt gives no
       such number, and counting the rows above every row costs the square of the rows), and a list of one row size
       asks only its first row. These live in the main window's panels, which scroll and do not scale their size.
    3. `test_row_heights` opens the Preferences window at all 31 scales and checks this; it also tells whether the
       letters of a row reach outside it as the style draws them.
    4. **The room rule** (decision 270). The other parts of a window round on their own (a search field 41 pixels
       high where 39 is exact, a gap of 9.6 that becomes 10, a list frame of 2 where 1.5 is exact), so rows that are
       exactly their height scaled can still need a few pixels more than the list gets. A window that holds a list
       therefore states the list's room at 100%: the height the rows would share if the program stood at 100%, for
       the window as large as it is now, as the property `listRoomAtFullSizeProperty` on the list (a double). The
       rows then divide the room the list really has in that proportion: as many rows of 100% fit in it as fit in the
       room at 100%, a fraction too (14.6 rows at 100% are 14.6 rows at every scale), each row still ending at its
       exact place rounded down. The window's height at 100% is its real height divided by the scale, as a fraction,
       so a window dragged taller grows both rooms alike and the rows keep their height. The room at 100% is that
       height less the window's other parts at 100%: the gaps from the same named constants the layout scales, and
       the fields, buttons, dropdowns and lines of words of the other rows, each measured by the style at 100%
       (`ScaledStyle::heightAtFullSize`). `CSectionsWindow` states it for its list; a list whose window states no
       room keeps rule 1. `test_row_heights` and Chrono Text's `test_list_room` check it at all 31 scales, also with
       the window dragged taller.
    5. **One loop draws every tick mark** (decision 268). The tick loop of `paintSlider` draws the larger tick mark
       too, at the place of its value's mark, with the same sum; a slider only names the value, with the property
       `largerTickProperty` (`CArrowSlider::setLargerTick`). A second drawing with a sum of its own drifted about 35
       pixels from the handle. `test_larger_tick` checks the place at all 31 scales.
14. **A known trap for every program that copies the scaling code.** A row that takes the line height of the font it
    is drawn in, rounded on its own, makes a list taller than in proportion: in a Preferences window of 26 rows the list
    was 29 pixels too tall at 105% (520 against 491.4), so a scroll bar appeared at every scale above 100% while the
    window itself scaled exactly. A short list hides it. The fix is item 13, in `ScaledStyle`, never a larger window.
