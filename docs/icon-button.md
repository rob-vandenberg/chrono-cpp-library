# Icon button

`CIconButton` (`src/chrono/icon_button/c_icon_button.h`) is a small round button, a `QToolButton`, with an icon or a symbol
in its middle:

```cpp
auto* star = new CIconButton(parent);
star->setSymbol(QStringLiteral("\u2605"));                                  // a symbol
star->setCheckable(true);

auto* lock = new CIconButton(parent);
lock->setSymbols(QStringLiteral("\U0001F513"), QStringLiteral("\U0001F512"));  // one for off, one for on
lock->setCheckable(true);

auto* details = new CIconButton(parent);
details->setIcon(chrono::toolbarIcon(QStringLiteral("message-information")));   // a QIcon
```

Its nine colours are in the UI theme, an icon, a background and a border for each of three states (D-054):

| State | When | Names in the theme file |
|---|---|---|
| normal | | `icon_button_icon`, `icon_button_background`, `icon_button_border` |
| active | pressed, or switched on | `icon_button_active_icon`, `..._active_background`, `..._active_border` |
| hover | the mouse is on it, or it is reached with the keyboard | `icon_button_hover_icon`, `..._hover_background`, `..._hover_border` |

One that is switched on, with the mouse on it, has the colours of hover and the border of active. A disabled one has a symbol
in the disabled text colour.

1. A plain symbol is drawn in the icon colour. A symbol the font has in colours, as the padlocks, keeps those; disabled it is
   paler. Of a symbol that exists both ways, U+FE0F after it asks for the coloured one: `U+1F5A8 U+FE0F` is a coloured printer.
2. A `QIcon` keeps the colours of its file. A program that draws one of its own asks `iconColour()` for the colour of the
   present state.
3. A symbol stands in the middle by what is really drawn of it, at every UI scaling; the two symbols of `setSymbols` have one
   size and one place.
4. The size is that of `iconSize()`; a program sets it with `chrono::scaledSize`.
5. A computer without a font that has the symbol shows an empty box.
