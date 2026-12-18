# The message box

`CMessageBox` (`src/chrono/message_box/c_message_box.h`): the program's question and message window, with an icon,
a text, buttons and, where asked, a tick box. It scales with the UI scaling and shows the program's own icons.

```cpp
CMessageBox::warning(parent, tr("Save"), tr("The file could not be saved."));
```

What it takes from the program: `CMessageBox::setScaling()` and `CMessageBox::setIcons()`. `chrono::useLibraryLook()`
sets both: the library's scaling and the icons `message-information`, `message-warning`, `message-critical` and
`message-question`.
