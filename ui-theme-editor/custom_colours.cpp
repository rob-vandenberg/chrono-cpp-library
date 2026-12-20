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
#include "custom_colours.h"

#include <array>

// --- Version ------------------------------------------------------------
// custom_colours.cpp 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: the colour picker's custom colours, alpha included (D-030)

namespace {

constexpr int cells = 16;

std::array<QColor, cells>& colours()
{
    static std::array<QColor, cells> all = [] {
        std::array<QColor, cells> white;
        white.fill(QColor(Qt::white));
        return white;
    }();
    return all;
}

} // namespace

int customColourCount()
{
    return cells;
}

QColor customColour(int cell)
{
    return cell >= 0 && cell < cells ? colours()[cell] : QColor();
}

void setCustomColour(int cell, const QColor& colour)
{
    if (cell >= 0 && cell < cells)
        colours()[cell] = colour;
}
