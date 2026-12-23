# The dialog box

`CDialogBox` (`src/chrono/dialog/c_dialog_box.h`): a box that tells something or asks something, with an icon, a text, buttons and, where
needed, a part of the program's own (D-070). New code uses it in place of [`CMessageBox`](message-box.md).

```cpp
const CDialogBox::Button skip(tr("Skip This Update"));
const CDialogBox::Button clicked = CDialogBox::ask(tr("Close"), tr("Save the file?"), CDialogBox::Type::Confirmation,
                                                   {{CDialogBox::Discard, skip}, {CDialogBox::Save, CDialogBox::Cancel}}, this);
if (clicked == skip)
    ...
```

1. **Types**: `Information`, `Confirmation`, `Success`, `Warning` and `Critical`, each with its icon in the base colour of that kind of message, and
   `Generic`, without an icon.
2. **Buttons**: a list `{Ok, Cancel}` stands at the right. Two lists, `{{Discard}, {Ok, Cancel}}`, are a group at the left and one at the right. They
   stand in the order of the list. A button is a predefined one (its words, translated by Qt, and its icon) or a text of the program.
3. **The answer**: `ask()` shows the box, waits, and returns the button that was clicked. Compare it with `==`.
4. **Enter** clicks the default button: `setDefaultButton()`, or else the first button that accepts. **Esc** and the close button stand for the escape
   button: `setEscapeButton()`, or else Cancel, the only button there is, or the only one that rejects. Without one, or while it is gray, the box stays
   open. A button's underlined letter works with Alt; in a box without a part
   of its own also alone.
   A button with an icon of the library and words of the program: `CDialog::Button(CDialog::Ok, tr("Import"))` (D-080).
5. **Ctrl+C** copies the title, the text and the buttons.
6. **A part of the program's own** stands below the text: `setPart(widget)`. After a change of its size: `refit()`. When the part says the text itself,
   `setTextVisible(false)` hides the text, and Ctrl+C still copies it.
7. **Place and size**: centred on the main application window at every opening, by the contents, without title bar and frame. On the screen when that
   window is hidden or minimized. The size is fixed and follows the contents and the UI scaling. A long text makes it higher, not wider, also when it
   holds a long word without spaces. A box is at least 420 pixels wide at 100%, and wide enough for its whole title: the title is measured in the font of
   the desktop's title bars, with room for the icon and three buttons (D-075). Only a too narrow screen cuts it.
8. **Spacing** at 100%: 12 around, 18 beside the icon, 6 between the parts, 24 above the buttons.

The main application window is found through the parents: the last window up from the box's parent. A window without a parent, whose boxes must open on
another window, names that one: `chrono::setMainWindowOf(window, mainWindow)` (`src/chrono/look/window_centring.h`).

Its title bar has a close button only; [where the desktop gives more](dialog-window.md#the-buttons-of-the-title-bar).

It blocks the windows behind it with [our own modal](window-blocker.md), not Qt's (D-073).

It is a `QDialog`: a box that doesn't wait is made as an object of its own and shown with `open()` or `show()`; `buttonClicked` tells which button was
clicked.
