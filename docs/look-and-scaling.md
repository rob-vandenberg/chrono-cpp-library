# Look and scaling

Everything in `src/chrono/look/`, in namespace `chrono`.

1. **The 51 window colours** (`theme.h`): `ThemeColour`, the same in every Chrono program, each with a light and a
   dark value. `themeColour(ThemeColour::Frame)` is the one of the theme in use; `useDarkColours(bool)` switches;
   `lightPalette()` and `darkPalette()` are the Qt palettes made of them. `useTheme(Theme)` shows a theme: it sets the
   named colours (`useDarkColours`), the palette of every window, and `menu_base` for every menu and dropdown list, all
   from the same light or dark. A program calls it at the start, when the user chooses another theme, and, with
   `Theme::System`, when the desktop switches (`QStyleHints::colorSchemeChanged`); never `useDarkColours` alone, or
   the parts the library paints (item 2) and the rest of a widget have different themes.
2. **Their painting** (`theme_painter.h`): buttons, fields, frames, column headers, sliders and scroll bars in those
   colours. `ScaledStyle` calls it.
3. **UI scaling** (`program_scale.h`, `scaled_sizes.h`, `scaled_style.h`): `setProgramScale(percent)` sets the scaling;
   `scaledSize(size)` gives a size at 100% at the scaling in use; `whenScaled(owner, apply)` runs `apply` now and at
   every change. `scaled_sizes.h` has the setters for margins, spacing, widths and icon sizes at 100%. `ScaledStyle`
   wraps Fusion and scales everything it draws: a program sets it with `QApplication::setStyle()`.
4. **Exact font sizes** (`exact_font.h`): fonts whose size at a scaling is exact, also in small steps; it uses the
   library's Noto Sans fonts.
5. **Windows** (`window_place.h`, `fixed_dialog.h`): a window keeps its size and place (`WindowPlace`; a place kept
   the old way as Qt's geometry is taken over with `takeOverGeometry`); a dialog box has a fixed size that follows the
   scaling (`FixedDialog`).
6. **Icons** (`toolbar_icon.h`): `toolbarIcon(name)` is the program's `:/art/icons-dark|light/<name>.svg` for the
   theme in use, or the library's own of that name.
7. **The one call** (`library_look.h`): `useLibraryLook()` hands all of this to the windows, the message box and the
   pop-up placement, and sets the program font.
8. **Alt underlines** (`underlined_letters.h`): `UnderlinedLetters::follow()`, once, shows the underlined letters of
   buttons, boxes and labels in the window in use while Alt is held, and hides them otherwise.
9. **Indented menu items** (`indented_menu_style.h`): `indentMenuItem(action, level)` indents a menu item by levels.
10. **The rule of scaling: a photocopier.** The program at a scale is the program at 100%, copied larger or smaller
    as a whole. What fits at 100% fits at every scale. Every window except the main window keeps its size at 100% and
    is shown at that size times the scale; its content scales with it, in proportion, so it never needs more room.
11. **Rows of lists and trees** (`ScaledStyle::rowSize`). A row is as wide as its words in the real font, which it is
    drawn in. Its height is not the line height of that font: the real font is the nearest size there is, often
    taller than the exact one, so rows that take its line height grow faster than the window around them.
    1. In a list (`QListView` in list mode, rows of their own size) every row ends where it ends exactly, rounded
       down: row r (from 0) is `floor((r + 1) × h × s) − floor(r × h × s)`, with h the row's height at 100% and s the
       scale. At 105% rows of 18 become 18, 19, 19, ... Together they are the rows at 100% scaled, rounded down, so a
       list is never taller than exactly in proportion, and has no scroll bar at any scale where it has none at 100%.
       The place counts the rows above as high as this one, so this is exact for rows of one height, as in the
       Settings window; where rows differ in height, each is still its height scaled, within one pixel.
    2. In a tree, and in a list whose rows all have one size, a row is its height at 100% scaled once,
       `scaledSize(h)`, like every other control. A row of a tree does not know its place from the top (Qt gives no
       such number, and counting the rows above every row costs the square of the rows), and a list of one row size
       asks only its first row. These live in the main window's panels, which scroll and do not scale their size.
    3. `test_row_heights` opens the Settings window at all 31 scales and checks this; it also tells whether the
       letters of a row reach outside it as the style draws them.
12. **A known trap for every program that copies the scaling code.** A row that takes the line height of the font it
    is drawn in, rounded on its own, makes a list taller than in proportion: in a Settings window of 26 rows the list
    was 29 pixels too tall at 105% (520 against 491.4), so a scroll bar appeared at every scale above 100% while the
    window itself scaled exactly. A short list hides it. The fix is item 11, in `ScaledStyle`, never a larger window.
