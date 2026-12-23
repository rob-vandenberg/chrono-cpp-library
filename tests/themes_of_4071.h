#pragma once

#include "chrono/look/colour_table.h"
#include "chrono/look/ui_theme_file.h"

#include <QString>

#include <optional>

// --- Version ------------------------------------------------------------
// themes_of_4071.h 5.0.72

// --- Version history ----------------------------------------------------
// v5.0.72: New: the built-in themes of 4.0.71, for tests that name colours (D-066)

// The built-in themes of 4.0.71, which never change. A test that names a colour, a link or an own colour takes these: the built-in themes
// of now get other values without a test to change.
inline QString pathOf4071(bool dark)
{
    return dark ? QStringLiteral(":/chrono/ui-themes/before-5.0.72/dark.json") : QStringLiteral(":/chrono/ui-themes/before-5.0.72/light.json");
}

inline chrono::ColourTable themeOf4071(bool dark)
{
    QString problem;
    const std::optional<chrono::ColourTable> theme = chrono::loadUiTheme(pathOf4071(dark), &problem);
    if (!theme)
        qFatal("%s", qPrintable(problem));
    return *theme;
}
