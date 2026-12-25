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
#include <QIcon>
#include <QPixmap>
#include <QString>

#include <optional>

class QWidget;

// --- Version ------------------------------------------------------------
// toolbar_icon.h 7.1.102

// --- Version history ----------------------------------------------------
// v7.1.102: Two kinds of high contrast and Custom (D-084)
// v4.0.63: An icon that follows the background it stands on (D-055)
// v3.1.32: disabledIconPixmap
// v3.1.28: An icon in a colour of choice
// v1.0.0: Moved into the Chrono C++ library
// v0.2.99: An icon for a background of its own
// v0.0.6: Copied from Chrono IP Scanner 0.0.3

namespace chrono {

// The size the icons are drawn for in art/icons-*/, in pixels at 100% (Chrono Rename's D-027): shown at exactly this size they need
// no scaling and every line falls on whole pixels.
inline constexpr int iconPixels = 24;

// One of the program's own icons, in the colors of the theme in use: art/icons-light or art/icons-dark, at :/art/ in its
// resources. Where the program has none of that name, the library's own of art/ in the library.
QIcon toolbarIcon(const QString& name);
// The one for this background, light or dark, and in a chosen line the one for that.
QIcon toolbarIconOn(const QColor& background, const QString& name, const QColor& chosen = {});
// The one for what it stands on: this colour of the widget's window, seen anew every time the icon is painted. So it is the right
// one after every change of those colours by itself, also in a window with colours of its own (D-055). `backgroundWhenOn` is the
// colour under the icon of a button that is switched on. While the widget is gone, or its style has no colours, as toolbarIcon.
QIcon toolbarIconFor(const QWidget* widget, ColourRole background, const QString& name, std::optional<ColourRole> backgroundWhenOn = {});
// The one of the theme in use, its first filled shape in `colour`: a message box's icon in its Messages colour. With `sign` its lines,
// such as the sign of a message, in that colour.
QIcon toolbarIconIn(const QString& name, const QColor& colour, const QColor& sign = {});
// The icon of a message in the Messages colours of this table; its sign is white, in high contrast it has the colour of the window.
enum class MessageKind { Information, Question, Success, Warning, Critical };
QIcon messageIcon(MessageKind kind, const ColourTable& colours);
// A disabled icon: its shape in one colour, the theme's disabled text, instead of a shade Qt calculates.
QPixmap disabledIconPixmap(const QPixmap& pixmap, const QColor& colour);

} // namespace chrono
