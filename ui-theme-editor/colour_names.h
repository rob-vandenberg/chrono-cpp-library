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
// colour_names.h 3.1.46

// --- Version history ----------------------------------------------------
// v3.1.46: A row can have a border (D-035)
// v3.1.45: RoleRow, rowOf and rowsOf in place of the pairs of roles (D-034)
// v3.1.35: followedName
// v3.1.26: The base colour groups; the gradient rows
// v3.1.18: The code names of the roles; which roles are foreground colours
// v3.1.17: Text and background on one row; the background a text sits on, for its preview
// v3.1.13: Initial release: the names of the colours as the UI Theme Editor shows them

// A group of roles as the colour editor lists it, in the order a person meets them on screen.
struct RoleGroup {
    QString name;
    QList<chrono::ColourRole> roles;
};

QList<RoleGroup> roleGroups();
QString roleName(chrono::ColourRole role);
QString baseColourName(chrono::BaseColour base);
// The name of a role another role follows, as its "follows" text names it: "Window background".
QString followedName(chrono::ColourRole role);

// A group box of the Base colours section, dark to light. The gradient is one row: its top stands for both.
struct BaseGroup {
    QString name;
    QList<chrono::BaseColour> bases;
};
QList<BaseGroup> baseGroups();
// The bottom of a gradient shown on one row with its top; none for any other base colour.
std::optional<chrono::BaseColour> pairedBase(chrono::BaseColour top);
// The role's name in the code (chrono::ColourRole), as the colour editor shows it after the name.
QString roleCodeName(chrono::ColourRole role);
// A colour drawn on top of something (a text, an icon, a mark), shown in the Foreground column.
bool isForeground(chrono::ColourRole role);
// A row of the colour editor: its name, and its colours for the Foreground, the Background and the Border column.
// Two colours in one column are a gradient, its top first.
struct RoleRow {
    QString name;
    QList<chrono::ColourRole> foreground;
    QList<chrono::ColourRole> background;
    QList<chrono::ColourRole> border = {};

    // Every role of the row, the foreground first.
    QList<chrono::ColourRole> roles() const;
};
// The row `role` stands on.
RoleRow rowOf(chrono::ColourRole role);
// The rows of a list of roles, each where the first of its roles stands.
QList<RoleRow> rowsOf(const QList<chrono::ColourRole>& roles);
// The background a text role is drawn on, for its preview; none for a role that is no text.
std::optional<chrono::ColourRole> backgroundOfText(chrono::ColourRole role);
