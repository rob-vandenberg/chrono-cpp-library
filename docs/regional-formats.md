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
(`Values.dateFormat`). The long date (`Group::LongDate`) follows the computer's long date (`QLocale::LongFormat`) or
has a format of the user's own (`Values.longDateFormat`). A format uses Qt's date letters, with the month written m:
d dd ddd dddd, m mm mmm mmmm, yy yyyy; a capital M is taken too. `toQtFormat()` turns such a format into Qt's, and Qt
writes the names of the days and months in the language of the program.

The page shows the long date only when the program asks for it (`Shown.hasLongDate`). While a date has a format of the
user's own, a legend right of the Date group shows the letters with what they give. The examples use the fixed date
25 April 2026, never today's date.

The Regional Formats page, `CRegionalFormatsSection`
(`src/chrono/sections_window/pages/c_regional_formats_section.h`), shows only the groups a program uses (`Shown.groups`, `Shown.hasCurrency` and `Shown.hasLongDate`), keeps them in the program's `QSettings`, and
calls the program's `use` function at every change, so the whole program writes its values the new way at once.

The settings live in the group `regional-formats/` of the program's `QSettings`. Before 2.0.2 the group was called
`localization/`. `read()` with the program's own settings takes those old keys over once: it moves them to
`regional-formats/` and removes them. Where `regional-formats/` has values already, those stay and the old keys are
only removed. An exported file of an older version, read by Import, is read from its old keys as it is.

The keys of the dates: `date-order` (`DMY`, `MDY`, `YMD` or `custom`), `date-separator`, `date-format` (with `custom`),
`long-date-follows-system` and `long-date-format`. Settings written before 2.1.4 are read as they are.
