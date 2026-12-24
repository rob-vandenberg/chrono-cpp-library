# CWindowBlocker: a window that blocks the others

`CWindowBlocker` (`src/chrono/dialog/c_window_blocker.h`): our own modal, without Qt's (D-073). Qt's modality and the desktop keep a drag away from a
blocked window, so the program that drags never learns that it is refused. With ours the windows behind get everything, and the library decides.

1. While a window that blocks is open, the other windows of the program get no keyboard and no mouse, and no shortcut of theirs works. They go on
   repainting and get their timers. A dialog opened from a dialog blocks everything behind it.
2. A blocked window can be moved, minimized and maximized by its title bar. Closing it is refused. A drop on it is refused.
3. The window in front goes on taking text and files in its fields. It refuses only what carries a `CDropSender`, such as a tab of a program.
4. When it closes, the window that had the keyboard before gets it back.
5. It stands above its own program, never above another.

[`CDialogBox`](dialog-box.md) and [`CDialogWindow`](dialog-window.md) with `setBlocking(true)` do this by themselves, with `exec()`, `open()` and
`show()`. Never call `setModal(true)` or `setWindowModality()`. For a dialog of Qt:

```cpp
QFileDialog files(parent, tr("Open"));
files.setOption(QFileDialog::DontUseNativeDialog);
if (CWindowBlocker::ask(&files) == QDialog::Accepted)  // in place of files.exec()
    ...
```

6. `CWindowBlocker::current()` is the window that waits for an answer now, in place of `QApplication::activeModalWidget()`. It knows one that is modal
   for Qt too, such as a [`CMessageBox`](message-box.md).
7. **A program that closes a window by itself** while another may stand in front of it calls `CWindowBlocker::close(window)`: Qt tells the program's own
   `close()` as the user's, which is refused for a blocked window. `closeFrom(window)` closes what was opened from it. Quitting the program needs nothing.
8. A window that saves a file is a `CSaveFileDialog`: Qt's own question whether to overwrite is modal for Qt, this one's is a `CDialogBox`, as is its message about a name that no file of this system can have. Qt's print
   window still asks by itself. The dialog of the desktop itself (a native one) is
   another program's window, and gets no keyboard this way: use Qt's.
9. Not for `QPrintDialog` on Windows: open it with its own `exec()` there. Tried with real input on Windows on 23 December 2026: Qt's windows for files,
   folders and colors work with our own blocking, but the print window never appeared. The cause isn't proven; a guess is that Windows' own print window can
   only run through `exec()`. On Linux it goes through `ask()` like the others.

The answer to a drop has its own page: [drag and drop](drag-and-drop.md).
