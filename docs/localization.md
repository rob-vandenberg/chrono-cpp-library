# Localization

`CLocalization` (`src/chrono/localization/c_localization.h`): how dates, times, numbers, amounts of money,
measurements and temperatures are written. Each group (`CLocalization::Group`: Date, Time, Numbers, FirstDay,
Measurement, Temperature) follows the computer's own settings, or holds the user's own values.

```cpp
CLocalization localization;                 // every group follows the computer
localization.setFollowsSystem(CLocalization::Group::Date, false);
```

The Localization page, `CLocalizationSection` (`src/chrono/sections_window/pages/c_localization_section.h`), shows
only the groups a program uses (`Shown.groups`, and `Shown.hasCurrency`), keeps them in the program's `QSettings`, and
calls the program's `use` function at every change, so the whole program writes its values the new way at once.
