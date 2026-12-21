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
#include <QString>

// --- Version ------------------------------------------------------------
// role_layout.h 3.1.49

// --- Version history ----------------------------------------------------
// v3.1.49: New: the sections, boxes and rows of the colour editor (D-039); from colour_names.h

// A row of the colour editor: its name, and its colours for the Foreground, the Background and the Border column.
// Two colours in one column are a gradient, its top first.
struct RoleRow {
    QString name;
    QList<chrono::ColourRole> foreground;
    QList<chrono::ColourRole> background;
    QList<chrono::ColourRole> border = {};
    // Half a row of space above it.
    bool gapBefore = false;

    // Every role of the row, the foreground first.
    QList<chrono::ColourRole> roles() const;
};

// A box of a section: the rows of one element, a row per state.
struct RoleBox {
    QString name;
    QList<RoleRow> rows;
};

// A section of the list on the left, in the order a person meets them on screen.
struct RoleGroup {
    QString name;
    QList<RoleBox> boxes;

    QList<chrono::ColourRole> roles() const;
};

const QList<RoleGroup>& roleGroups();
// The row `role` stands on.
RoleRow rowOf(chrono::ColourRole role);
