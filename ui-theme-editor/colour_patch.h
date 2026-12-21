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

#include <QColor>

class QPainter;
class QRect;

// --- Version ------------------------------------------------------------
// colour_patch.h 4.0.52

// --- Version history ----------------------------------------------------
// v4.0.52: Initial release: a colour as the UI Theme Editor shows it on a button or in a dropdown

// Paints a colour in a place, on a chequerboard where it is see-through.
void paintColourPatch(QPainter& painter, const QRect& place, const QColor& colour);
// The same for a gradient, from its top colour down to its bottom colour.
void paintColourPatch(QPainter& painter, const QRect& place, const QColor& top, const QColor& bottom);
