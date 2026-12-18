# Pop-up placement

`CPopupPlacement` (`src/chrono/popup_placement/c_popup_placement.h`) opens every menu, submenu and dropdown list
inside its own window when it fits there; Qt itself looks only at the edges of the screen. Install it once, after the
`QApplication` is made (`useLibraryLook()` does):

```cpp
CPopupPlacement::install();
```

With no room below, a menu or list opens upwards; with no room on the right, to the left. A submenu opens on the other
side of its menu. One that fits in neither way stays where Qt put it.

Every program also gives Qt `-nograb` (README.md): without it, an open menu or list takes the keyboard of the whole
desktop on X11.
