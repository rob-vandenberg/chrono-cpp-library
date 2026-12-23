# The dialog window

`CDialogWindow` (`src/chrono/dialog/c_dialog_window.h`): a window of a program built on `QDialog` that can be resized (D-070, D-073). It stands on top of
the main application window, never on top of another program, and has no minimize button, as far as [the desktop](#the-buttons-of-the-title-bar) allows. There are two kinds.

## A window beside the main window

The main window stays usable. [`CAboutBox`](about-box.md) and [`CSectionsWindow`](sections-window.md), so also Preferences and Keyboard Shortcuts, are such windows.

```cpp
class CReportWindow : public CDialogWindow { ... };

CReportWindow window(parent);
window.keepPlace(settings, "report-window", QSize(800, 600));
window.show();
```

1. **The first time** it opens centred on the main application window, by the contents; on the screen when that window is hidden or minimized. How the
   main application window is found: [the dialog box](dialog-box.md).
2. **After that** it opens where and as large as it was left. `keepPlace(settings, key, first, smallest)` keeps its place and size for the next start
   too, with the keys of [`WindowPlace`](look-and-scaling.md). Without that call they last as long as the object.
3. It has a maximize button.

## A window with fields

`setBlocking(true)`: everything behind it waits ([our own modal](window-blocker.md)).

```cpp
CDialogWindow window(parent);
window.setBlocking(true);
window.setContents(fields, {CDialog::Ok, CDialog::Cancel});  // a layout, and the buttons of a dialog box
window.setFirstSize(QSize(420, 0));                          // of the contents, at 100%; 0 is as small as it can be
if (window.exec() == QDialog::Accepted)
    ...
```

4. It opens centred every time, in its first size, and remembers nothing. It has no maximize button.
5. **It is never smaller than what shows everything**, and has no largest size. It gets no scroll bars of its own; a list in it has its own, and grows
   with the window.
6. **A message** is a `CWrappedLabel` (`src/chrono/dialog/c_wrapped_label.h`): it always wraps, also in a word without spaces that is too long. The height
   of the window follows it at once, also while the user drags the window narrower.
   `window.setMessageLine(label)`, after `setContents()`, puts it in the room above the buttons, which is 24 pixels at 100% with and without a message; only
   a message of more lines makes the window higher (D-080).
7. **The buttons** are those of [the dialog box](dialog-box.md), at the left and at the right. A click on the escape button is `reject()`, on every other
   one `accept()`; a window that must check first overrides `accept()`. Enter clicks the default button: the first at the right, or
   `setDefaultButton()`. Esc and the close button are `reject()`; the escape button is Cancel, else the last one, or `setEscapeButton()`.
8. The keyboard starts in the first field, or where the program put it.
9. `setContents()` and `setFirstSize()` work for a window beside the main window too, with or without `keepPlace()`.

## The buttons of the title bar

A dialog box and a window with fields ask the desktop for a close button only, a window beside the main window for maximize and close. The desktop
decides. KWin, of KDE, ignores what a window asks for (found with KWin 6.6.4, D-075):

1. It gives a minimize button to every window of the usual types. Under KWin on X11 every `CDialog`, and every dialog of Qt's own that `CWindowBlocker::ask()` shows, such as a file window, therefore has the window type "utility"
   (`Qt::WA_X11NetWmWindowTypeUtility`), which has none; `chrono::leaveOutMinimizeButton()` in `src/chrono/dialog/title_bar_buttons.h` is the one place that
   chooses it. Such a window isn't in Alt+Tab; the main window is. It gets the keyboard when it opens because
   `CDialog` asks for it. While the main window is hidden or minimized, KWin gives the button all the same.
2. On Wayland a program can't take the minimize button away.
3. It gives a maximize button to every window that can be resized, also to a window with fields.

`tests/test_title_bar` asks a real KWin, on a closed screen of its own, what it gave, on X11 and on Wayland: a flag of Qt proves nothing.
`tests/under_kwin.sh x11|wayland <program>` runs any program there.
