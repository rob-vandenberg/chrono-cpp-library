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

#include "hsv_colour.h"
#include "chrono/look/colour_table.h"

#include <QHash>
#include <QString>

#include <array>
#include <optional>

// --- Version ------------------------------------------------------------
// edited_theme.h 7.0.89

// --- Version history ----------------------------------------------------
// v7.0.89: The theme of an application (D-082)
// v4.0.53: Initial release: a theme with the HSV numbers of its colours (D-046)

// A theme in the UI Theme Editor: the library's colour table, and beside it the HSV numbers of every colour. The two
// always agree: a colour given as HSV numbers sets its RGB, a colour given as RGB gets the numbers of it.
class EditedTheme : public chrono::ColourTable
{
public:
    explicit EditedTheme(const chrono::ColourTable& table);

    HsvColour baseHsv(chrono::BaseColour base) const;
    // Of the role's own colour, or of the base colour it follows.
    HsvColour roleHsv(chrono::ColourRole role) const;

    void setBase(chrono::BaseColour base, const HsvColour& colour);
    void setColour(chrono::ColourRole role, const HsvColour& colour);
    // The role follows its base colour again.
    void clearColour(chrono::ColourRole role);

    // The colours that only an application has (D-082), by the application and the name in its UI theme file. The numbers are those of its
    // own colour, or of the base colour it follows.
    HsvColour applicationHsv(const QString& application, const QString& name) const;
    void setApplicationColour(const QString& application, const QString& name, const HsvColour& colour);
    void setApplicationFollowed(const QString& application, const QString& name, chrono::BaseColour base);
    // The base colour it follows; while it has its own colour, the one it followed last, at first the one that looks most like it.
    chrono::BaseColour applicationFollowed(const QString& application, const QString& name) const;
    // As a file gives it.
    void takeApplicationColour(const QString& application, const QString& name, const chrono::ApplicationColour& colour);

    // Two themes that look the same differ when an entered number does.
    bool operator==(const EditedTheme& other) const = default;

private:
    std::array<HsvColour, chrono::baseColourCount> m_baseHsv;
    std::array<std::optional<HsvColour>, chrono::colourRoleCount> m_ownHsv;
    // By "application/name", as in the table.
    QHash<QString, HsvColour> m_applicationHsv;
    QHash<QString, chrono::BaseColour> m_applicationFollowed;
};
