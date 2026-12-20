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

class QWidget;

// --- Version ------------------------------------------------------------
// window_colours.h 3.0.12

// --- Version history ----------------------------------------------------
// v3.0.12: New: per-window colours, a window keeps a colour table of its own (decision 272)

namespace chrono {

// The colours a widget is painted with: the table of its style, which is the program's (useTheme) unless its window
// has colours of its own. Without the library's style anywhere, the light theme's.
const ColourTable& coloursOf(const QWidget* widget);

// Gives the window, and everything in it, these colours instead of the theme's: its palette, its menus and dropdown
// lists, and its children, also those added later. A change of the program's theme leaves them alone. Called again,
// it changes the window's colours to the new ones.
void giveOwnColours(QWidget* window, const ColourTable& colours);

} // namespace chrono
