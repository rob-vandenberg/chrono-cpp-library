# Drag and drop: what became of a drop

`src/chrono/drag_and_drop/drop_answer.h` (D-074): something of the program itself, such as a tab, is dragged to another instance. The drag alone doesn't tell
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

A window that is blocked needs none of this: [`CWindowBlocker`](window-blocker.md) refuses for it. A drag without a `CDropSender` gets the ordinary refusal.

## Tested before every push

Tests that send events to a window can't show what a system passes on between two programs: 5.1.79 passed them, and lost every refusal on Wayland. So a change
in `drop_answer` or in `CWindowBlocker` is pushed only after a drag with a real mouse between two running programs, on X11 and on Wayland, on closed test
screens: onto a window that takes it; onto one that refuses it, blocked and by itself; onto the desktop; and onto a window of another program that ignores it,
that takes text, that copies everything and that moves everything. The last five are all "nobody".
