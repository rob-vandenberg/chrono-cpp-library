# Keyboard shortcuts and key pairs

`CKeyboardShortcutsSection` (`src/chrono/sections_window/pages/c_keyboard_shortcuts_section.h`) lists a program's
commands with their keys, and lets the user add, change and remove keys. A program describes its commands in a
`CShortcutProgram`:

1. `actions()`: each command's id (never shown), its group (the heading), its name and, in a program with several
   lists, its sub-section.
2. `keys(id)`, `defaultKeys(id)`, `setKeys(keys)` and `saveKeys()`.
3. Optional: `isReserved`, `isSameKey`, `mayShareKey` for keys that may not or may be shared, and `ownSubSection`,
   `editOwn`, `removeOwn` for commands the user makes.

The pages go into a Preferences window with `CKeyboardShortcutsSection::addTo(window, program)`, or into a window of their
own, `CShortcutsWindow` (`c_shortcuts_window.h`). `CKeyQuestion` asks for a key (`newKey`)
and asks about a key that is already in use (`reassign`), each in a [`CDialogBox`](dialog-box.md) with a part of its own,
`CKeyCatcher` and `CReassignWords`.

A key pressed with Shift and a sign goes by the key without Shift, on the keyboard in use: Ctrl+Shift+8, never Ctrl+Shift+\*. Qt tells of such a press
by its sign, but runs only the first form. `CKeyboardLayout` (`c_keyboard_layout.h`) knows which key is under a sign, from Qt's own key mapper on Linux and
from Windows itself there. `CKeyPairs::pressed()` names a press, `waysToWrite()` gives every form in which a shortcut can stand for it, `isSamePress()` compares
two shortcuts, and `corrected()` repairs a kept one. Letters, function keys and the number pad stay as they are. A sign that no key of the keyboard gives keeps the form that Qt
runs: Ctrl+*, without Shift. On a French keyboard a digit needs Shift: there that press is Ctrl+1, as Qt has it, and Ctrl+Shift+1 only when no command has Ctrl+1. `isSameKey()` uses `isSamePress()` by itself. On Wayland the keyboard is known only when a window gets it: `CKeyboardLayout::whenKnown()` calls back then.

Key pairs: a key may be two keys in a row (Ctrl+K, Ctrl+C). `CKeyPairs` (`c_key_pairs.h`) runs them in one window:
after the first key it waits, and the next key goes to nothing else; Esc, a click or another window ends it. Before a
pair runs, the widget with the focus gets a `CKeyPairEvent`, and may take the keys for its own use. Keys of the number
pad are keys of their own here, never the same as those of the main row.
