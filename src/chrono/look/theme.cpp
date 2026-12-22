// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono C++ library, shared by every Chrono program.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.


#include "chrono/look/theme.h"
#include "chrono/look/colour_table.h"
#include "chrono/look/scaled_style.h"

#include <QApplication>
#include <QGuiApplication>
#include <QStyleHints>
#include <QWidget>

// --- Version ------------------------------------------------------------
// theme.cpp 4.0.71

// --- Version history ----------------------------------------------------
// v4.0.71: A text box of several lines has the background of fields (D-065)
// v3.1.44: A list, a tree or a table has the text colour of lists, ListText (D-033)
// v3.1.13: useColours: a table of the program's choosing, painted again at once
// v3.0.12: The named colours gave way to the colour table of each style; useTheme gives the program's style its table
// v2.1.5: useTheme: the named colours and the palette of a theme, always together
// v1.0.0: Moved into the Chrono C++ library
// v0.0.6: Copied from Chrono IP Scanner 1.5.156

namespace chrono {

QString themeName(Theme theme)
{
    return theme == Theme::Light ? QStringLiteral("light")
         : theme == Theme::Dark  ? QStringLiteral("dark")
                                 : QStringLiteral("system");
}

Theme themeFromName(const QString& name)
{
    return name == QLatin1String("light") ? Theme::Light
         : name == QLatin1String("dark")  ? Theme::Dark
                                          : Theme::System;
}

bool isDark(Theme theme)
{
    return theme == Theme::System ? QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark
                                  : theme == Theme::Dark;
}

QPalette lightPalette()
{
    return ColourTable::light().palette();
}

QPalette darkPalette()
{
    return ColourTable::dark().palette();
}

void useTheme(Theme theme)
{
    useColours(isDark(theme) ? ColourTable::dark() : ColourTable::light());
}

void useColours(const ColourTable& colours)
{
    if (auto* style = qobject_cast<ScaledStyle*>(QApplication::style()))
        style->setColours(colours);
    QApplication::setPalette(colours.palette());
    // Lists, trees and tables have a text colour of their own; the dropdown lists among them keep that of menus.
    QApplication::setPalette(colours.listPalette(), "QAbstractItemView");
    // So has a text box of several lines its background, that of the other fields (D-065).
    for (const char *kind : {"QTextEdit", "QPlainTextEdit"})
        QApplication::setPalette(colours.textBoxPalette(), kind);
    for (const char *kind : {"QMenu", "QComboBoxPrivateContainer", "QComboBoxListView"})
        QApplication::setPalette(colours.menuPalette(), kind);
    // A colour that is no part of the palette changes no palette, so nothing would be painted again by itself.
    for (QWidget* widget : QApplication::allWidgets())
        widget->update();
}

} // namespace chrono
