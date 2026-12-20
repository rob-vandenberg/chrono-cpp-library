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
// colour_names.h 3.1.13

// --- Version history ----------------------------------------------------
// v3.1.13: Initial release: the names of the colours as the UI Theme Editor shows them

// A group of roles as the colour editor lists it, in the order a person meets them on screen.
struct RoleGroup {
    QString name;
    QList<chrono::ColourRole> roles;
};

QList<RoleGroup> roleGroups();
QString roleName(chrono::ColourRole role);
QString baseColourName(chrono::BaseColour base);
