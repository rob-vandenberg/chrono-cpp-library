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
#include "chrono/look/ui_theme_file.h"

#include <cmath>
#include <utility>

// --- Version ------------------------------------------------------------
// colour_table.cpp 3.1.14

// --- Version history ----------------------------------------------------
// v3.1.14: The splitter grip and the preview panel's tab and arrow
// v3.1.13: The built-in themes are read from their UI theme files; shades can be changed; the keys of the names
// v3.0.12: New: the colour table of UI theme part 2, base colours and the roles made from them (decision 278)

namespace chrono {

namespace {

// The names of the base colours and the roles in a UI theme file, in the order of their enums.
constexpr std::array<const char*, baseColourCount> baseKeys{
    "background",
    "surface",
    "raised",
    "text",
    "text_muted",
    "text_disabled",
    "line",
    "line_soft",
    "accent",
    "link",
    "visited",
    "warning",
    "danger",
    "black",
};

constexpr std::array<const char*, colourRoleCount> roleKeys{
    "window_background",
    "window_separator",
    "splitter_bar",
    "splitter_grip",
    "preview_tab",
    "preview_tab_arrow",
    "group_border",
    "text",
    "text_in_fields",
    "text_placeholder",
    "text_secondary",
    "text_disabled",
    "text_alarm",
    "text_link",
    "text_visited",
    "selection_background",
    "selection_text",
    "focus_ring",
    "button_background",
    "button_top",
    "button_bottom",
    "button_pressed",
    "button_border",
    "button_text",
    "field_background",
    "field_alternate_row",
    "field_border",
    "list_border",
    "group_row_background",
    "header_top",
    "header_bottom",
    "header_border",
    "tooltip_background",
    "tooltip_text",
    "menu_background",
    "scrollbar_groove",
    "scrollbar_handle",
    "scrollbar_handle_hover",
    "slider_groove",
    "slider_fill",
    "slider_handle",
    "slider_tick",
    "indicator_border",
    "indicator_inside",
    "indicator_mark",
    "icon",
    "message_danger",
    "key_free",
    "key_taken",
    "edge_light",
    "edge_midlight",
    "edge_mid",
    "edge_dark",
    "edge_shadow",
};

// A built-in theme from its file; the file is part of the library, so a fault in it is the library's.
ColourTable builtIn(bool dark)
{
    const QString path = dark ? QStringLiteral(":/chrono/ui-themes/dark.ini") : QStringLiteral(":/chrono/ui-themes/light.ini");
    ColourTable table(dark);
    QString problem;
    if (!readUiTheme(path, table, &problem))
        qFatal("The built-in UI theme %s cannot be read: %s", qPrintable(path), qPrintable(problem));
    return table;
}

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

QString baseColourKey(BaseColour base)
{
    return QLatin1String(baseKeys.at(indexOf(base)));
}

std::optional<BaseColour> baseColourFromKey(const QString& key)
{
    for (std::size_t i = 0; i < baseKeys.size(); ++i) {
        if (key == QLatin1String(baseKeys.at(i)))
            return static_cast<BaseColour>(i);
    }
    return std::nullopt;
}

QString colourRoleKey(ColourRole role)
{
    return QLatin1String(roleKeys.at(indexOf(role)));
}

std::optional<ColourRole> colourRoleFromKey(const QString& key)
{
    for (std::size_t i = 0; i < roleKeys.size(); ++i) {
        if (key == QLatin1String(roleKeys.at(i)))
            return static_cast<ColourRole>(i);
    }
    return std::nullopt;
}

ColourTable::ColourTable(bool dark)
    : m_dark(dark)
{
    m_bases.fill(QColor(Qt::black));
    m_shades.fill(Shade{BaseColour::Background, 0});
}

ColourTable ColourTable::dark()
{
    static const ColourTable table = builtIn(true);
    return table;
}

ColourTable ColourTable::light()
{
    static const ColourTable table = builtIn(false);
    return table;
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
    return m_shades.at(indexOf(role));
}

void ColourTable::setShade(ColourRole role, const Shade& shade)
{
    m_shades.at(indexOf(role)) = shade;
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

const QHash<QString, QColor>& ColourTable::programColoursGivenAlone() const
{
    return m_ownProgramColours;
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
