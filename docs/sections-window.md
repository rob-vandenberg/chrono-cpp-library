# The sections window

`CSectionsWindow` (`src/chrono/sections_window/c_sections_window.h`): a window with a list of sections on the left, the
page of the chosen section on the right, a row of buttons below, and, when the program asks for it with
`enableSearch()`, a search field above the list. It knows nothing
of what its pages hold. It is resizable, scales with the UI scaling, and keeps its size and place in a `QSettings`. It is a
[`CDialogWindow`](dialog-window.md) beside the main window: it can be maximized, not minimized (D-073).

```cpp
CSectionsWindow window(&settings, "myWindow", QSize(760, 600), QSize(760, 600));  // first and smallest, at 100%
int general = window.addSection(tr("General"), page);
window.addSection(tr("Colours"), otherPage, general);  // a sub-section
```

`addDivider()` puts a thin line in the list below the sections added so far, in the colour of `WindowSeparator` (D-069):

```cpp
window.addSection(tr("Services"), servicesPage);
window.addDivider();
window.addSection(tr("Keyboard"), keyboardPage);
```

A divider is no section: section numbers don't count it, and the mouse and the keys pass over it. It shows only while the
list has a section above it and one below it, so a search can hide it.

Every size is given at 100%; the window scales it. The window is never narrower than its widest page and its buttons need. A window that calls `fixSmallestSize()` in its constructor, as
Preferences and Keyboard Shortcuts do, keeps exactly the smallest size it was given; a page that needs more room gets a scroll bar (D-090).

The search finds a page by its name and by the words on it
(`CPageSearch`). `setKeys()` (`CSectionKeys`) gives the keyboard keys that go to the search field and move between sections (F3 and
Ctrl+F, Page Up, Page Down). They work from everywhere in the window, but a dropdown, a number field, and a list or table on a
page keep Page Up and Page Down for themselves; at the end of a list nothing happens. Other keys for these commands work from there
too. `CKeyPairs` (see
[keyboard shortcuts](keyboard-shortcuts.md)) lets a window have shortcuts of two keys in a row.

What the window takes from the look comes through `CWindowLook` (`c_window_look.h`): the scaling, the frame colour,
the icons and the keeping of its place. `chrono::useLibraryLook()` fills it in; a program may set its own parts with
`CWindowLook::setParts()`.

The list of sections is as wide as its longest name needs, with no margin after it, and at least 180 at 100%.

The list of sections at the left is painted in the role `SidebarBackground`, not in the background of every
other list (`ListRowBackground`). The groups of a settings page are filled with `GroupBackground` inside their
frame; unless a UI theme gives it a colour of its own, it follows `WindowBackground`.
