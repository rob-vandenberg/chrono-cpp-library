# The About box

`CAboutBox` (`src/chrono/about_box/c_about_box.h`): the program's icon, name and version, the copyright, the link to its
repository, the license in a field of its own, Check for Update and Close. It is a resizable window, a
[`CDialogWindow`](dialog-window.md): the first time centred on the main application window, and with `keepPlace(settings, key)` after that where and as
large as the user left it, also after a restart.

```cpp
CAboutBox box({.displayName = "My Program", .version = "1.0.0", .firstReleaseYear = 2026,
               .repositoryUrl = "https://github.com/...", .licenseFile = "/usr/share/my-program/LICENSE"}, parent);
box.exec();
```

An empty `repositoryUrl` leaves out the link line and Check for Update; `checksForUpdate = false` leaves out the button alone.
`frameColour` gives one window a border of the licence of its own, where a program has windows in different colours (D-048). It takes from the program, if it sets them:
`setScaling()` (without it, it draws at 100%), `setFrameColour()` (without it, and without `frameColour`, the border has
the theme's `GroupBorder` (D-068)) and `setFrameRadius()`. Check for Update emits
`checkForUpdateRequested()`; `setUpdateAnswer()` shows the answer beside it. `rescale()` follows a change of the UI
scaling; `retranslate()` a change of language (it also runs by itself on `QEvent::LanguageChange`).
