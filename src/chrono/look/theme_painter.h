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

#include <QStyle>

class QPainter;
class QStyleOption;
class QStyleOptionComplex;
class QWidget;

// --- Version ------------------------------------------------------------
// theme_painter.h 7.1.102

// --- Version history ----------------------------------------------------
// v7.1.102: Two kinds of high contrast and Custom (D-084)
// v7.0.85: The window is called Preferences (D-079)
// v4.0.70: An editable dropdown is painted as a whole (D-063)
// v3.1.45: paintSelectedRow draws a flat row, without a border (D-034)
// v3.1.35: The menu bar, the progress bar, the scroll corner, the size grip and the toolbar separator
// v3.1.33: paintSelectedRow reads the state it is given, for a whole row or one cell
// v3.1.31: paintSelectedRow
// v3.0.12: Each part is painted with the colour table it is given
// v2.2.11: largerTickProperty
// v1.0.0: Moved into the Chrono C++ library
// v0.0.6: Copied from Chrono IP Scanner 1.5.133

namespace chrono {

// The property of a slider that names the value whose tick mark is drawn larger, as an int; without it every mark
// is of its usual size.
inline constexpr const char* largerTickProperty = "largerTick";

// The parts Fusion would otherwise shade by itself from the palette, drawn by the program from the given colour table
// (cpp-application-requirements.md, section 9.3 item 3): button fill and outline, field outlines, frames, column
// headers, scroll bars, the slider groove, tick boxes and round buttons, menu separators, the menu bar, the progress bar,
// the scroll corner, the size grip and the toolbar separator. Each is drawn at its
// real size, its one-pixel lines through the middle of whole pixels, also when the painter is enlarged or reduced
// (section 10.8, trap 14). Each returns false for a part it does not draw.
bool paintThemedPrimitive(const ColourTable& colours, QStyle::PrimitiveElement element, const QStyleOption* option, QPainter* painter,
                          const QWidget* widget);
bool paintThemedControl(const ColourTable& colours, QStyle::ControlElement element, const QStyleOption* option, QPainter* painter,
                        const QWidget* widget);
// The background of a selected item that is not focused (State_Selected without State_HasFocus in the option), also
// the panel under a tree row's branches: flat grey, Hover's under the mouse; in high contrast with an outline. A focused item keeps the
// selection blue. False for an item this does not draw; after true the caller draws the item as not selected.
bool paintSelectedRow(const ColourTable& colours, const QStyleOption* option, QPainter* painter, const QWidget* widget);
// In high contrast an arrow of a dropdown, a menu or a button wholly in the colour of the text beside it; Qt's own is a pale one. False when it
// is not drawn.
bool paintClearArrow(const ColourTable& colours, QStyle::PrimitiveElement element, const QStyleOption* option, QPainter* painter);
// The scroll bar, the slider, the number box and the editable dropdown, each as a whole.
bool paintThemedComplex(const ColourTable& colours, const QStyle* style, QStyle::ComplexControl control, const QStyleOptionComplex* option,
                        QPainter* painter, const QWidget* widget);

} // namespace chrono
