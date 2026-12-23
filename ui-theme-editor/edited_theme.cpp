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

#include "colour_names.h"

#include <limits>

// --- Version ------------------------------------------------------------
// edited_theme.cpp 7.0.89

// --- Version history ----------------------------------------------------
// v7.0.89: The theme of an application (D-082)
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

namespace {

QString applicationKey(const QString& application, const QString& name)
{
    return application + QLatin1Char('/') + name;
}

// The base colour nearest to `colour`; no part of a gradient, which one colour can't follow.
BaseColour nearestBase(const ColourTable& table, const QColor& colour)
{
    BaseColour nearest = BaseColour::Text;
    int least = std::numeric_limits<int>::max();
    for (const BaseGroup& group : baseGroups()) {
        if (pairedBase(group.bases.constFirst()))
            continue;
        for (const BaseColour base : group.bases) {
            const QColor one = table.base(base);
            const int red = one.red() - colour.red(), green = one.green() - colour.green(), blue = one.blue() - colour.blue();
            const int distance = red * red + green * green + blue * blue;
            if (distance < least) {
                least = distance;
                nearest = base;
            }
        }
    }
    return nearest;
}

} // namespace

HsvColour EditedTheme::applicationHsv(const QString& application, const QString& name) const
{
    const QString key = applicationKey(application, name);
    const auto own = m_applicationHsv.constFind(key);
    return own != m_applicationHsv.constEnd() ? *own : baseHsv(applicationFollowed(application, name));
}

void EditedTheme::setApplicationColour(const QString& application, const QString& name, const HsvColour& colour)
{
    ColourTable::setColour(application, name, {std::nullopt, colour.colour()});
    m_applicationHsv.insert(applicationKey(application, name), colour);
}

void EditedTheme::setApplicationFollowed(const QString& application, const QString& name, BaseColour base)
{
    const QString key = applicationKey(application, name);
    ColourTable::setColour(application, name, {base, QColor()});
    m_applicationHsv.remove(key);
    m_applicationFollowed.insert(key, base);
}

BaseColour EditedTheme::applicationFollowed(const QString& application, const QString& name) const
{
    return m_applicationFollowed.value(applicationKey(application, name), BaseColour::Text);
}

void EditedTheme::takeApplicationColour(const QString& application, const QString& name, const chrono::ApplicationColour& colour)
{
    if (colour.followed) {
        setApplicationFollowed(application, name, *colour.followed);
        return;
    }
    m_applicationFollowed.insert(applicationKey(application, name), nearestBase(*this, colour.own));
    setApplicationColour(application, name, HsvColour::of(colour.own));
}
