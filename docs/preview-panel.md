# Preview panel

`src/chrono/preview_panel/c_preview_panel.h` gives a list a preview panel at its right, as Chrono IP Scanner shows the
details of a device:

1. **The splitter bar** between the list and the panel (`CPreviewSplitter`): 8 pixels wide at 100%, in the role
   `SplitterBar`, with five round dots in its middle in the role `SplitterGrip`. Dragged all the way to the right, it
   closes the panel.
2. **The handle bar** (`CPreviewHandleBar`) in the window's right margin of 12 pixels, beside the list and as tall as
   it: a tab 10 pixels wide with 1 pixel free on each side, two lines of text tall, in the middle of the list's
   height, in the role `PreviewTab`. Its triangle, in the role `PreviewTabArrow`, points right while the panel is
   closed (a click opens it) and left while it is open (a click closes it). It is clicked only, never dragged; the
   pointer is a pointing hand over the tab, and its tooltip says "Details".
3. **Outward**: the panel opens outward, so the window grows wider by the panel and the list keeps its width; where
   the screen has no room, the window moves left first, and only then the list gives. Closing makes the window
   narrower again by what the panel added. Dragging the splitter bar keeps the window's width: the list takes the
   room. Dragged shut, the panel hides when the mouse is let go and the window gives back the room it still holds.
   A maximized window stays as it is, and the list gives. At the start the window's size, kept or first, already holds
   the open panel: the panel opens inside it, and closing makes the window narrower by its room. A page that shows
   later with the panel open widens the window.
4. **One switch**: several panels can share one checkable button (the sample main window's round (i) "Details" on
   its tab bar, with View > Show details). The button, the menu item and every handle bar open and close together,
   and two panels on one switch (two tabs) share one widening of the window.
5. **A page of a Preferences window**: with `followSection()`, arriving at the page with the panel open widens the
   window and leaving it narrows it again.
   With `keepWindowWidth()` the panel never changes the width or the place of its window: it takes its room from the list and
   gives it back (D-059). Both sample windows of the UI Theme Editor use it (D-060).
   Without that switch, the room of a panel that follows its page is not in the size the window keeps: it comes when the page shows, also
   when the window opens on that page. So a window closed on that page opens as wide as before (D-061).
6. **In a scrolling page** the handle bar stands at the right edge of the scroll area, clipped to what shows, and
   moves with the scroll bar.
7. **Its own background**: the panel is painted in the role `PreviewBackground`.
8. **Kept**: whether the panel is open, and its width in lines of text (so it scales with the program), are kept in
   the program's settings under `<key>-open` and `<key>-width`.

## How to use it

```cpp
auto* preview = new CPreviewPanel(section, list, panel, button, settings, QStringLiteral("devices-preview"));
sectionLayout->addWidget(preview->splitter());
```

`section` is the widget that holds the list; put `splitter()` where the list was. The handle bar stands right of the
splitter, in the margin the layout leaves free beside it (12 pixels, scaled). `button` is the shared switch, or
`nullptr` for a panel of its own. The last argument `openAtFirst` says whether the panel is open while nothing is
kept. `setOpen()` opens and closes it from the program, `openChanged()` tells every change, `showKeptWidth()` is
called when a tab with a panel on the same switch comes to the front. Sizes are at 100% and scale with the program's
UI scaling.

The UI Theme Editor's two sample windows use it ([UI Theme Editor](ui-theme-editor.md)); `tests/test_preview_panel`
checks the handle bar's place and arrow, a click that opens outward and closes, dragging shut, opening outward at the
start, the width kept in lines, a scrolling page, a Settings page that widens and narrows, and two tabs on one switch.
