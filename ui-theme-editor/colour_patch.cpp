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

#include "colour_patch.h"
#include "editor_colours.h"

#include "chrono/look/program_scale.h"

#include <QLinearGradient>
#include <QPainter>
#include <QRect>

// --- Version ------------------------------------------------------------
// colour_patch.cpp 7.0.84

// --- Version history ----------------------------------------------------
// v7.0.84: No colour of the interface in the code (D-077)
// v4.0.52: Initial release: the chequerboard and the colour, or the gradient, on it

using chrono::scaledSize;

void paintColourPatch(QPainter& painter, const QRect& place, const QColor& colour)
{
    paintColourPatch(painter, place, colour, colour);
}

void paintColourPatch(QPainter& painter, const QRect& place, const QColor& top, const QColor& bottom)
{
    if (top.alpha() < 255 || bottom.alpha() < 255) {
        const int square = scaledSize(6);
        painter.save();
        painter.setClipRect(place);
        for (int y = place.top(); y <= place.bottom(); y += square) {
            for (int x = place.left(); x <= place.right(); x += square) {
                const bool light = ((x - place.left()) / square + (y - place.top()) / square) % 2 == 0;
                painter.fillRect(QRect(x, y, square, square), editorColour(light ? "chequer_light" : "chequer_dark"));
            }
        }
        painter.restore();
    }
    if (top == bottom) {
        painter.fillRect(place, top);
        return;
    }
    QLinearGradient gradient(place.topLeft(), place.bottomLeft());
    gradient.setColorAt(0, top);
    gradient.setColorAt(1, bottom);
    painter.fillRect(place, gradient);
}
