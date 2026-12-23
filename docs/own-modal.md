# Our own modal, and the answer to a drop

## A window that blocks the others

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
8. A window that saves a file is a `CSaveFileDialog`: Qt's own question whether to overwrite is modal for Qt, this one's is a `CDialogBox`. Qt's print
   window still asks by itself. The dialog of the desktop itself (a native one) is
   another program's window, and gets no keyboard this way: use Qt's.
9. Not for `QPrintDialog` on Windows: open it with its own `exec()` there. Tried with real input on Windows on 23 December 2026: Qt's windows for files,
   folders and colors work with our own blocking, but the print window never appeared. The cause isn't proven; a guess is that Windows' own print window can
   only run through `exec()`. On Linux it goes through `ask()` like the others.

## A drop, and what became of it

`src/chrono/dialog/drop_answer.h` (D-074): something of the program itself, such as a tab, is dragged to another instance. The drag alone doesn't tell
a refusal from a drop on the desktop. So the receiver also tells the sender over a local connection, whose name travels with the drag.

The program that drags:

```cpp
CDropSender sender;
sender.attach(drag);  // the drag has its data already
drag->exec(Qt::MoveAction | Qt::CopyAction | CDropSender::refusal, Qt::MoveAction);
switch (sender.result()) {
case CDropSender::Result::Taken: ...    // only now it leaves
case CDropSender::Result::Refused: ...  // it stays
case CDropSender::Result::Nobody: ...   // the desktop, or a window of another program, whatever that did with it
}
```

What `exec()` reports says nothing: Wayland passes on no link action, so there a refusal comes back as a copy, and a program of someone else can report
a copy as well. Only a window of our own programs refuses, and says so over the connection. Everything else is nobody.

The window that receives, whatever its reason to say no:

```cpp
void dragEnterEvent(QDragEnterEvent* event) { chrono::drop_answer::noticed(event->mimeData()); ... }
void dragLeaveEvent(QDragLeaveEvent*) { chrono::drop_answer::left(); }
void dropEvent(QDropEvent* event)
{
    if (!mayTake(event)) {
        chrono::drop_answer::refuse(event);  // in dragEnterEvent and dragMoveEvent too
        return;
    }
    event->setDropAction(Qt::MoveAction);
    event->accept();
    chrono::drop_answer::take(event, [this] { keepIt(); });  // runs once the sender knows it
}
```

A window that is blocked needs none of this: `CWindowBlocker` refuses for it. A drag without a `CDropSender` gets the ordinary refusal.

## Tested before every push

Tests that send events to a window can't show what a system passes on between two programs: 5.1.79 passed them, and lost every refusal on Wayland. So a change
in `drop_answer` or in `CWindowBlocker` is pushed only after a drag with a real mouse between two running programs, on X11 and on Wayland, on closed test
screens: onto a window that takes it; onto one that refuses it, blocked and by itself; onto the desktop; and onto a window of another program that ignores it,
that takes text, that copies everything and that moves everything. The last five are all "nobody".
