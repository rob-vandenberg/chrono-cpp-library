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


#pragma once

#include "chrono/look/colour_table.h"

#include <QColor>
#include <QPalette>

#include <optional>

// --- Version ------------------------------------------------------------
// theme.h 7.1.102

// --- Version history ----------------------------------------------------
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v3.1.13: useColours
// v3.0.12: The named colours (ThemeColour, themeColour, useDarkColours, usesDarkColours) gave way to the colour table
//          (colour_table.h) of each style; useTheme gives the program's style its table
// v2.1.5: useTheme: the named colours and the palette of a theme, always together
// v1.0.0: Moved into the Chrono C++ library
// v0.0.6: Copied from Chrono IP Scanner 1.5.133

namespace chrono {

// HighContrastLight and HighContrastDark: black text on white and light text on black, for people who see little. Custom: the colours of setCustomColours.
enum class Theme { System, Light, Dark, HighContrastLight, HighContrastDark, Custom };

QString themeName(Theme theme);
Theme themeFromName(const QString& name);

// What the choice comes to now. A system that does not say counts as light; so does Custom without colours as the system.
bool isDark(Theme theme);

// The colours of every window, from the colour table of each theme (colour_table.h).
QPalette lightPalette();
QPalette darkPalette();

// The colours that this choice shows now.
ColourTable coloursOf(Theme theme);

// The one place for colours from elsewhere, such as an imported theme: Theme::Custom shows them. None takes them away; Custom is then as
// System. It only keeps them: useTheme(Theme::Custom) shows them. Every program keeps its own file of them (saveUiTheme).
void setCustomColours(const std::optional<ColourTable>& colours);
const std::optional<ColourTable>& customColours();

// Shows the theme: the program's style gets the theme's colour table, every window its palette, and every menu and
// dropdown list the menu background. The two always go together: what the library paints itself (theme_painter) takes
// the colour table of the widget's style, the rest of a widget its palette. A window with colours of its own
// (giveOwnColours, window_colours.h) keeps them.
void useTheme(Theme theme);
// The same with a table of the program's choosing, such as one loaded from a UI theme file. Everything painted in the
// program's colours is painted again at once.
void useColours(const ColourTable& colours);

} // namespace chrono
