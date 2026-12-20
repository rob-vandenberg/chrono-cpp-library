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


#include "chrono/look/colour_table.h"

#include <cmath>
#include <utility>

// --- Version ------------------------------------------------------------
// colour_table.cpp 3.0.12

// --- Version history ----------------------------------------------------
// v3.0.12: New: the colour table of UI theme part 2, base colours and the roles made from them (decision 278)

namespace chrono {

namespace {

// In the order of BaseColour.
constexpr std::array<QRgb, baseColourCount> darkBases{
    0xff202326, // background
    0xff1a1c1f, // surface
    0xff292c30, // raised
    0xfffcfcfc, // text
    0xffa1a9b1, // text_muted
    0xff6e7175, // text_disabled
    0xff505357, // line
    0xff303336, // line_soft
    0xff3daee9, // accent
    0xff1d99f3, // link
    0xff9b59b6, // visited
    0xffd9302c, // danger
    0xff000000, // black
};

constexpr std::array<QRgb, baseColourCount> lightBases{
    0xffeff0f1, // background
    0xffffffff, // surface
    0xfffcfcfc, // raised
    0xff232629, // text
    0xff707d8a, // text_muted
    0xffa0a4a8, // text_disabled
    0xffb8babc, // line
    0xffc6c8ca, // line_soft
    0xff3daee9, // accent
    0xff2980b9, // link
    0xff7f8c8d, // visited
    0xffd9302c, // danger
    0xff000000, // black
};

// In the order of ColourRole: each role's base and how much lighter or darker, chosen to come as close as possible
// to the colours of library 2.2.11.
constexpr std::array<Shade, colourRoleCount> darkShades{{
    {BaseColour::Background, 0}, // window_background
    {BaseColour::Raised, 9}, // window_separator
    {BaseColour::LineSoft, 0}, // group_border
    {BaseColour::Text, 0}, // text
    {BaseColour::Text, 0}, // text_in_fields
    {BaseColour::TextMuted, 0}, // text_placeholder
    {BaseColour::TextDisabled, 0}, // text_disabled
    {BaseColour::Danger, 0}, // text_alarm
    {BaseColour::Link, 0}, // text_link
    {BaseColour::Visited, 0}, // text_visited
    {BaseColour::Accent, 0}, // selection_background
    {BaseColour::Text, 0}, // selection_text
    {BaseColour::Accent, 0}, // focus_ring
    {BaseColour::Raised, 0}, // button_background
    {BaseColour::Raised, 9}, // button_top
    {BaseColour::Raised, 5}, // button_bottom
    {BaseColour::Accent, -50}, // button_pressed
    {BaseColour::Line, 0}, // button_border
    {BaseColour::Text, 0}, // button_text
    {BaseColour::Surface, 0}, // field_background
    {BaseColour::Surface, 1}, // field_alternate_row
    {BaseColour::Line, 0}, // field_border
    {BaseColour::Surface, -5}, // list_border
    {BaseColour::Raised, 6}, // header_top
    {BaseColour::Raised, 4}, // header_bottom
    {BaseColour::Line, -2}, // header_border
    {BaseColour::Raised, 0}, // tooltip_background
    {BaseColour::Text, 0}, // tooltip_text
    {BaseColour::Raised, 0}, // menu_background
    {BaseColour::Surface, 0}, // scrollbar_groove
    {BaseColour::Line, 0}, // scrollbar_handle
    {BaseColour::Accent, 0}, // scrollbar_hover
    {BaseColour::Line, 0}, // slider_groove
    {BaseColour::Accent, 0}, // slider_fill
    {BaseColour::Raised, 5}, // slider_handle
    {BaseColour::Line, 0}, // slider_tick
    {BaseColour::Line, 35}, // indicator_border
    {BaseColour::Surface, 0}, // indicator_inside
    {BaseColour::Accent, 0}, // indicator_mark
    {BaseColour::Text, 0}, // icon
    {BaseColour::Danger, 0}, // message_danger
    {BaseColour::Raised, 9}, // edge_light
    {BaseColour::Raised, 5}, // edge_midlight
    {BaseColour::Raised, -37}, // edge_mid
    {BaseColour::Raised, -63}, // edge_dark
    {BaseColour::Black, 0}, // edge_shadow
}};

constexpr std::array<Shade, colourRoleCount> lightShades{{
    {BaseColour::Background, 0}, // window_background
    {BaseColour::LineSoft, 20}, // window_separator
    {BaseColour::LineSoft, 0}, // group_border
    {BaseColour::Text, 0}, // text
    {BaseColour::Text, 0}, // text_in_fields
    {BaseColour::TextMuted, 0}, // text_placeholder
    {BaseColour::TextDisabled, 0}, // text_disabled
    {BaseColour::Danger, 0}, // text_alarm
    {BaseColour::Link, 0}, // text_link
    {BaseColour::Visited, 0}, // text_visited
    {BaseColour::Accent, 0}, // selection_background
    {BaseColour::Surface, 0}, // selection_text
    {BaseColour::Accent, 0}, // focus_ring
    {BaseColour::Raised, 0}, // button_background
    {BaseColour::Raised, 0}, // button_top
    {BaseColour::Raised, -4}, // button_bottom
    {BaseColour::Accent, 53}, // button_pressed
    {BaseColour::Line, 0}, // button_border
    {BaseColour::Text, 0}, // button_text
    {BaseColour::Surface, 0}, // field_background
    {BaseColour::Surface, -3}, // field_alternate_row
    {BaseColour::Line, 0}, // field_border
    {BaseColour::Line, 0}, // list_border
    {BaseColour::Background, 26}, // header_top
    {BaseColour::Background, -4}, // header_bottom
    {BaseColour::LineSoft, 0}, // header_border
    {BaseColour::Surface, -3}, // tooltip_background
    {BaseColour::Text, 0}, // tooltip_text
    {BaseColour::Surface, 0}, // menu_background
    {BaseColour::Surface, 0}, // scrollbar_groove
    {BaseColour::Line, 0}, // scrollbar_handle
    {BaseColour::Accent, 0}, // scrollbar_hover
    {BaseColour::LineSoft, 0}, // slider_groove
    {BaseColour::Accent, 0}, // slider_fill
    {BaseColour::Surface, 0}, // slider_handle
    {BaseColour::Text, -21}, // slider_tick
    {BaseColour::Line, -22}, // indicator_border
    {BaseColour::Surface, 0}, // indicator_inside
    {BaseColour::Accent, 0}, // indicator_mark
    {BaseColour::Text, 0}, // icon
    {BaseColour::Danger, 0}, // message_danger
    {BaseColour::Surface, 0}, // edge_light
    {BaseColour::Surface, -3}, // edge_midlight
    {BaseColour::LineSoft, 0}, // edge_mid
    {BaseColour::Line, -24}, // edge_dark
    {BaseColour::Text, 16}, // edge_shadow
}};

QHash<QString, QHash<QString, ProgramRole>>& programGroups()
{
    static QHash<QString, QHash<QString, ProgramRole>> groups;
    return groups;
}

QString programKey(const QString& group, const QString& name)
{
    return group + QLatin1Char('/') + name;
}

std::size_t indexOf(ColourRole role)
{
    return static_cast<std::size_t>(role);
}

std::size_t indexOf(BaseColour base)
{
    return static_cast<std::size_t>(base);
}

} // namespace

QColor shaded(const QColor& base, int lighter)
{
    const int towards = lighter > 0 ? 255 : 0;
    const double part = std::abs(lighter) / 100.0;
    const auto mix = [towards, part](int channel) {
        return static_cast<int>(std::lround(channel + (towards - channel) * part));
    };
    return QColor(mix(base.red()), mix(base.green()), mix(base.blue()));
}

void addColourGroup(const QString& group, const QList<ProgramRole>& roles)
{
    QHash<QString, ProgramRole> named;
    for (const ProgramRole& role : roles)
        named.insert(role.name, role);
    programGroups().insert(group, named);
}

ColourTable::ColourTable(bool dark)
    : m_dark(dark)
{
    const auto& bases = dark ? darkBases : lightBases;
    for (std::size_t i = 0; i < bases.size(); ++i)
        m_bases.at(i) = QColor(bases.at(i));
}

ColourTable ColourTable::dark()
{
    return ColourTable(true);
}

ColourTable ColourTable::light()
{
    return ColourTable(false);
}

bool ColourTable::isDark() const
{
    return m_dark;
}

QColor ColourTable::base(BaseColour base) const
{
    return m_bases.at(indexOf(base));
}

void ColourTable::setBase(BaseColour base, const QColor& colour)
{
    m_bases.at(indexOf(base)) = colour;
}

Shade ColourTable::shade(ColourRole role) const
{
    return (m_dark ? darkShades : lightShades).at(indexOf(role));
}

QColor ColourTable::colour(ColourRole role) const
{
    const QColor& own = m_ownColours.at(indexOf(role));
    if (own.isValid())
        return own;
    const Shade made = shade(role);
    return shaded(base(made.base), made.lighter);
}

void ColourTable::setColour(ColourRole role, const QColor& colour)
{
    m_ownColours.at(indexOf(role)) = colour;
}

QColor ColourTable::colour(const QString& group, const QString& name) const
{
    const auto groupFound = programGroups().constFind(group);
    if (groupFound == programGroups().constEnd())
        return {};
    const auto roleFound = groupFound->constFind(name);
    if (roleFound == groupFound->constEnd())
        return {};
    const QColor own = m_ownProgramColours.value(programKey(group, name));
    if (own.isValid())
        return own;
    const Shade made = m_dark ? roleFound->dark : roleFound->light;
    return shaded(base(made.base), made.lighter);
}

void ColourTable::setColour(const QString& group, const QString& name, const QColor& colour)
{
    if (colour.isValid())
        m_ownProgramColours.insert(programKey(group, name), colour);
    else
        m_ownProgramColours.remove(programKey(group, name));
}

QPalette ColourTable::palette() const
{
    QPalette palette;
    const std::pair<QPalette::ColorRole, ColourRole> roles[] = {
        {QPalette::Window, ColourRole::WindowBackground},
        {QPalette::WindowText, ColourRole::Text},
        {QPalette::Base, ColourRole::FieldBackground},
        {QPalette::AlternateBase, ColourRole::FieldAlternateRow},
        {QPalette::Text, ColourRole::TextInFields},
        {QPalette::PlaceholderText, ColourRole::TextPlaceholder},
        {QPalette::Button, ColourRole::ButtonBackground},
        {QPalette::ButtonText, ColourRole::ButtonText},
        {QPalette::BrightText, ColourRole::TextAlarm},
        {QPalette::Highlight, ColourRole::SelectionBackground},
        {QPalette::HighlightedText, ColourRole::SelectionText},
        {QPalette::Link, ColourRole::TextLink},
        {QPalette::LinkVisited, ColourRole::TextVisited},
        {QPalette::ToolTipBase, ColourRole::TooltipBackground},
        {QPalette::ToolTipText, ColourRole::TooltipText},
        {QPalette::Light, ColourRole::EdgeLight},
        {QPalette::Midlight, ColourRole::EdgeMidlight},
        {QPalette::Mid, ColourRole::EdgeMid},
        {QPalette::Dark, ColourRole::EdgeDark},
        {QPalette::Shadow, ColourRole::EdgeShadow},
        {QPalette::Accent, ColourRole::SelectionBackground},
    };
    for (const auto& [paletteRole, role] : roles)
        palette.setColor(paletteRole, colour(role));
    for (const QPalette::ColorRole paletteRole : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText})
        palette.setColor(QPalette::Disabled, paletteRole, colour(ColourRole::TextDisabled));
    return palette;
}

QPalette ColourTable::menuPalette() const
{
    // Every menu and every dropdown list has the menu background, in both themes.
    QPalette menus = palette();
    for (const QPalette::ColorRole paletteRole : {QPalette::Window, QPalette::Base, QPalette::Button})
        menus.setColor(paletteRole, colour(ColourRole::MenuBackground));
    return menus;
}

} // namespace chrono
