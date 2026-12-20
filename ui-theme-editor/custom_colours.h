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

// --- Version ------------------------------------------------------------
// custom_colours.h 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: the colour picker's custom colours, alpha included (D-030)

// The colour picker's 16 custom colours, shared by every picker of the program; they start white. Kept here, not in
// Qt's shared custom colours, because Qt keeps only their red, green and blue, and these keep their alpha too.
int customColourCount();
QColor customColour(int cell);
void setCustomColour(int cell, const QColor& colour);
