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

#pragma once

#include <Qt>

class QModelIndex;
class QPainter;
class QRect;
class QWidget;

// --- Version ------------------------------------------------------------
// c_section_divider.h 5.0.73

// --- Version history ----------------------------------------------------
// v5.0.73: Initial release

// The row of a divider in the list of a CSectionsWindow: a thin line in the colour of a window separator, that belongs to no section.
namespace CSectionDivider {

constexpr int isDividerRole = Qt::UserRole + 5;  // after those of CRowEnds
constexpr int noSection = -1;                    // in the place of the number of a section

bool isOn(const QModelIndex &index);
// Of its row, in the UI scaling.
int height();
void paint(QPainter *painter, const QRect &row, const QWidget *list);

} // namespace CSectionDivider
