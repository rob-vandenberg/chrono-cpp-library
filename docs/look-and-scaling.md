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
