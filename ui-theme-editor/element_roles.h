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

#include <QList>
#include <QPoint>

#include <optional>

class QWidget;

// --- Version ------------------------------------------------------------
// element_roles.h 3.1.28

// --- Version history ----------------------------------------------------
// v3.1.28: The base colour of a message box's icon
// v3.1.14: Initial release: the colours an element of the sample windows uses, for click to find

// An element that paints itself names here all the colours it uses; they stand in place of those of its kind.
void giveColourRoles(QWidget* element, const QList<chrono::ColourRole>& roles);

// The colours (roles) the element at `globalPlace` uses, `clicked` being the widget the click went to: of the first
// widget from there up to its window that is a known kind or named its own colours.
QList<chrono::ColourRole> rolesOf(const QWidget* clicked, const QPoint& globalPlace);

// The Messages base colour a message box's icon is drawn in, when `clicked` is that icon.
std::optional<chrono::BaseColour> messageColourOf(const QWidget* clicked);
