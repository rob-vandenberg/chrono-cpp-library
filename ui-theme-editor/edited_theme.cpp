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

#include "edited_theme.h"

// --- Version ------------------------------------------------------------
// edited_theme.cpp 4.0.53

// --- Version history ----------------------------------------------------
// v4.0.53: Initial release: a theme with the HSV numbers of its colours (D-046)

using chrono::BaseColour;
using chrono::ColourRole;
using chrono::ColourTable;

EditedTheme::EditedTheme(const ColourTable& table)
    : ColourTable(table)
{
    for (int i = 0; i < chrono::baseColourCount; ++i)
        m_baseHsv.at(static_cast<std::size_t>(i)) = HsvColour::of(base(static_cast<BaseColour>(i)));
    for (int i = 0; i < chrono::colourRoleCount; ++i) {
        const QColor own = ownColour(static_cast<ColourRole>(i));
        if (own.isValid())
            m_ownHsv.at(static_cast<std::size_t>(i)) = HsvColour::of(own);
    }
}

HsvColour EditedTheme::baseHsv(BaseColour base) const
{
    return m_baseHsv.at(static_cast<std::size_t>(base));
}

HsvColour EditedTheme::roleHsv(ColourRole role) const
{
    return m_ownHsv.at(static_cast<std::size_t>(role)).value_or(baseHsv(followed(role)));
}

void EditedTheme::setBase(BaseColour base, const HsvColour& colour)
{
    ColourTable::setBase(base, colour.colour());
    m_baseHsv.at(static_cast<std::size_t>(base)) = colour;
}

void EditedTheme::setColour(ColourRole role, const HsvColour& colour)
{
    ColourTable::setColour(role, colour.colour());
    m_ownHsv.at(static_cast<std::size_t>(role)) = colour;
}

void EditedTheme::clearColour(ColourRole role)
{
    ColourTable::setColour(role, QColor());
    m_ownHsv.at(static_cast<std::size_t>(role)).reset();
}
