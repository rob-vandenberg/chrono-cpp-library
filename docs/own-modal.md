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
8. A question that Qt's own file window asks, such as whether to overwrite, stays modal for Qt. The dialog of the desktop itself (a native one) is
   another program's window, and gets no keyboard this way: use Qt's.

## A drop, and what became of it

`src/chrono/dialog/drop_answer.h` (D-074): something of the program itself, such as a tab, is dragged to another instance. The drag alone doesn't tell
a refusal from a drop on the desktop. So the receiver also tells the sender over a local connection, whose name travels with the drag.

The program that drags:

```cpp
CDropSender sender;
sender.attach(drag);  // the drag has its data already
const Qt::DropAction reported = drag->exec(Qt::MoveAction | Qt::CopyAction | CDropSender::refusal, Qt::MoveAction);
switch (sender.result(reported)) {
case CDropSender::Result::Taken: ...    // only now it leaves
case CDropSender::Result::Refused: ...  // it stays
case CDropSender::Result::Nobody: ...   // the desktop or another program
}
```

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
