# Regional Formats

Regional Formats is the new name of what used to be called Localization: how dates, times, numbers, currency, measurements and temperatures are written. A program's own Localization section is this group.

`CRegionalFormats` (`src/chrono/regional_formats/c_regional_formats.h`): how dates, times, numbers, amounts of money,
measurements and temperatures are written. Each group (`CRegionalFormats::Group`: Date, Time, Numbers, FirstDay,
Measurement, Temperature) follows the computer's own settings, or holds the user's own values.

```cpp
CRegionalFormats formats;                   // every group follows the computer
formats.setFollowsSystem(CRegionalFormats::Group::Date, false);
```

Dates (2.1.4). A program writes a date with `shortDate(QDate)` and `longDate(QDate)`; each returns the date as text.
The short date is written in an order with a separator, or, with the order `Custom`, in a format of the user's own
(`Values.dateFormat`). The long date (`Group::LongDate`) is the computer's long date (`QLocale::LongFormat`) or
has a format of the user's own (`Values.longDateFormat`). The two dates follow the computer together, or neither does (D-081):
`setFollowsSystem()` with either group holds for both. A format uses Qt's date letters, with the month written m:
d dd ddd dddd, m mm mmm mmmm, yy yyyy; a capital M is taken too. `toQtFormat()` turns such a format into Qt's. The names of the days and months are written in the language of the
program, never in the computer's: a program calls `CRegionalFormats::setProgramLanguage(code)` (for example `en_US`) at
the start and at every change of language, before its texts are translated again: the change of the texts makes the
page show its legend and examples again. The example program offers the 13 languages of the Chrono programs.

The page shows the long date only when the program asks for it (`Shown.hasLongDate`). The Date group starts with one tick box,
"Follow the system", which holds for both dates; `followSystem(Group::LongDate)` is null. Below it stand the heading Short date with its fields and
example, and the heading Long date with its format and example, each with the same gap above it: 12 at 100%, on top of the room between the lines. Ticked, all fields are gray and show the computer's values.
Without the long date the first part is the same. While there is a date format to type (Custom, or the long date),
a legend right of the Date group shows the letters with what they give. With the gaps of 12 above both headings the two dates are
exactly as high as the legend, whose rows divide the height of the dates among them, so the frame has one height with and without it; no room is kept for a hidden legend. A program without the long date shows the legend
only with Custom, and its frame is higher then. In every program
and all fields of both dates start at the same place, in every language and at every scale. The examples use the fixed date
25 April 2026, never today's date.

The Regional Formats page, `CRegionalFormatsSection`
(`src/chrono/sections_window/pages/c_regional_formats_section.h`), shows only the groups a program uses (`Shown.groups`, `Shown.hasCurrency` and `Shown.hasLongDate`), keeps them in the program's `QSettings`, and
calls the program's `use` function at every change, so the whole program writes its values the new way at once.

The settings live in the group `regional-formats/` of the program's `QSettings`. Before 2.0.2 the group was called
`localization/`. `read()` with the program's own settings takes those old keys over once: it moves them to
`regional-formats/` and removes them. Where `regional-formats/` has values already, those stay and the old keys are
only removed. An exported file of an older version, read by Import, is read from its old keys as it is.

The keys of the dates: `date-order` (`DMY`, `MDY`, `YMD` or `custom`), `date-separator`, `date-format` (with `custom`),
`long-date-follows-system` and `long-date-format`. Settings written before 2.1.4 are read as they are. Before 7.0.88 each date followed the
computer by itself: when one of the two had a format of its own, neither follows now, and the other one keeps the computer's values. An Import does the same.
