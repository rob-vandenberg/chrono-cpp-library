# The dialog window

`CDialogWindow` (`src/chrono/dialog/c_dialog_window.h`): a window of a program built on `QDialog` that can be resized, minimized and maximized (D-070).
[`CAboutBox`](about-box.md) is one.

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
3. `setStaysOnTop(true)`: it stays above the other windows, and has no minimize button.
