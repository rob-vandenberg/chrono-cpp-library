// SPDX-License-Identifier: AGPL-3.0-only
//
// CRowEnds, what stands at the right of the rows of a list of sections, in every Chrono program.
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

#include "chrono/sections_window/c_section_divider.h"

#include "chrono/look/window_colours.h"
#include "chrono/sections_window/c_window_look.h"

#include <QModelIndex>
#include <QPainter>
#include <QWidget>

// --- Version ------------------------------------------------------------
// c_section_divider.cpp 5.0.73

// --- Version history ----------------------------------------------------
// v5.0.73: Initial release

namespace {

constexpr int rowHeight = 11;
constexpr int besideLine = 6;  // as in a menu

} // namespace

bool CSectionDivider::isOn(const QModelIndex &index)
{
    return index.data(isDividerRole).toBool();
}

int CSectionDivider::height()
{
    return CWindowLook::scaledSize(rowHeight);
}

void CSectionDivider::paint(QPainter *painter, const QRect &row, const QWidget *list)
{
    const int beside = CWindowLook::scaledSize(besideLine);
    const QRect line(row.left() + beside, row.center().y(), row.width() - 2 * beside, 1);
    painter->fillRect(line, chrono::coloursOf(list).colour(chrono::ColourRole::WindowSeparator));
}
