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
#include <optional>
#include <QString>

// --- Version ------------------------------------------------------------
// colour_names.h 4.0.52

// --- Version history ----------------------------------------------------
// v4.0.52: baseRowName; followedName is gone: no role follows another one (D-045)
// v4.0.51: Three gradients, each on one row (D-044)
// v3.1.49: The sections and rows moved to role_layout.h (D-039)
// v3.1.46: A row can have a border (D-035)
// v3.1.45: RoleRow, rowOf and rowsOf in place of the pairs of roles (D-034)
// v3.1.35: followedName
// v3.1.26: The base colour groups; the gradient rows
// v3.1.18: The code names of the roles; which roles are foreground colours
// v3.1.17: Text and background on one row; the background a text sits on, for its preview
// v3.1.13: Initial release: the names of the colours as the UI Theme Editor shows them

// The name of a colour, for the title of the colour picker: its row, and which colour of the row: "Button border".
QString roleName(chrono::ColourRole role);
QString baseColourName(chrono::BaseColour base);
// The name of its row in the Base colours section: a gradient's top without the word "top".
QString baseRowName(chrono::BaseColour base);

// A group box of the Base colours section. A gradient is one row: its top stands for both.
struct BaseGroup {
    QString name;
    QList<chrono::BaseColour> bases;
};
QList<BaseGroup> baseGroups();
// The bottom of a gradient shown on one row with its top; none for any other base colour.
std::optional<chrono::BaseColour> pairedBase(chrono::BaseColour top);
// The role's name in the code (chrono::ColourRole), as the colour editor shows it after the name.
QString roleCodeName(chrono::ColourRole role);
// The background a text role is drawn on, for its preview; none for a role that is no text.
std::optional<chrono::ColourRole> backgroundOfText(chrono::ColourRole role);
