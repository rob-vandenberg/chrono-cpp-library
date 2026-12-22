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

#include <QString>

#include <optional>

class QWidget;

// --- Version ------------------------------------------------------------
// element_roles.h 4.0.67

// --- Version history ----------------------------------------------------
// v4.0.67: An element can show a base colour beside its roles (D-059)
// v3.1.45: giveColourRoles takes the colours to frame (D-034)
// v3.1.36: The name of the clicked element and the part clicked
// v3.1.28: The base colour of a message box's icon
// v3.1.14: Initial release: the colours an element of the sample windows uses, for click to find

// What a click on an element of the sample windows found: its name in plain words, every colour (role) it uses, and
// the colours of the part clicked, which the editor frames; with no part named, all of them are framed. An element that shows a
// base colour has that too.
struct ClickedElement {
    QString name;
    QList<chrono::ColourRole> roles;
    QList<chrono::ColourRole> part;
    std::optional<chrono::BaseColour> base = {};
};

// An element that paints itself names here all the colours it uses, and what it is called; they stand in place of
// those of its kind. `part`: those of its state after a click, to be framed; empty when all of them are.
void giveColourRoles(QWidget* element, const QList<chrono::ColourRole>& roles, const QString& name,
                     const QList<chrono::ColourRole>& part = {});
// Beside its roles, the base colour such an element shows.
void giveBaseColour(QWidget* element, chrono::BaseColour base);

// The colours (roles) the element at `globalPlace` uses, `clicked` being the widget the click went to: of the first
// widget from there up to its window that is a known kind or named its own colours.
QList<chrono::ColourRole> rolesOf(const QWidget* clicked, const QPoint& globalPlace);
// The same element with its name and the part clicked.
ClickedElement elementAt(const QWidget* clicked, const QPoint& globalPlace);

// The Messages base colour a message box's icon is drawn in, when `clicked` is that icon.
std::optional<chrono::BaseColour> messageColourOf(const QWidget* clicked);
