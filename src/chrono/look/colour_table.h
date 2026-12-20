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

#include <QColor>
#include <QHash>
#include <QList>
#include <QPalette>
#include <QString>

#include <array>
#include <optional>

// --- Version ------------------------------------------------------------
// colour_table.h 3.1.14

// --- Version history ----------------------------------------------------
// v3.1.14: The splitter grip and the preview panel's tab and arrow
// v3.1.13: Warning base colour; splitter bar, secondary text, group row and key roles; shades can be changed; keys for files
// v3.0.12: New: the colour table of UI theme part 2, base colours and the roles made from them (decision 278)

namespace chrono {

// The colours a theme starts from. Every role below is one of them or a shade of one, so changing a base colour
// changes every role made from it.
enum class BaseColour {
    Background,
    Surface,
    Raised,
    Text,
    TextMuted,
    TextDisabled,
    Line,
    LineSoft,
    Accent,
    Link,
    Visited,
    Warning,
    Danger,
    Black,
};
inline constexpr int baseColourCount = static_cast<int>(BaseColour::Black) + 1;

// One entry per role, never one per place (UI-COLOURS-AND-UI-EDITOR.md, section 2). In groups, as a person sees them.
enum class ColourRole {
    // Window
    WindowBackground,
    WindowSeparator,
    SplitterBar,
    SplitterGrip,
    PreviewTab,
    PreviewTabArrow,
    // Settings group
    GroupBorder,
    // Text
    Text,
    TextInFields,
    TextPlaceholder,
    TextSecondary,
    TextDisabled,
    TextAlarm,
    TextLink,
    TextVisited,
    // Selection and focus
    SelectionBackground,
    SelectionText,
    FocusRing,
    // Button
    ButtonBackground,
    ButtonTop,
    ButtonBottom,
    ButtonPressed,
    ButtonBorder,
    ButtonText,
    // Field and list
    FieldBackground,
    FieldAlternateRow,
    FieldBorder,
    ListBorder,
    GroupRowBackground,
    // List header
    HeaderTop,
    HeaderBottom,
    HeaderBorder,
    // Tooltip and menu
    TooltipBackground,
    TooltipText,
    MenuBackground,
    // Scroll bar
    ScrollbarGroove,
    ScrollbarHandle,
    ScrollbarHandleHover,
    // Slider
    SliderGroove,
    SliderFill,
    SliderHandle,
    SliderTick,
    // Tick box and radio
    IndicatorBorder,
    IndicatorInside,
    IndicatorMark,
    // Icon
    Icon,
    // Messages
    MessageDanger,
    // Keyboard shortcut buttons: a key that can be taken, and one that is in use
    KeyFree,
    KeyTaken,
    // Qt's 3D edges
    EdgeLight,
    EdgeMidlight,
    EdgeMid,
    EdgeDark,
    EdgeShadow,
};
inline constexpr int colourRoleCount = static_cast<int>(ColourRole::EdgeShadow) + 1;

// A role's colour as made from its base: the base itself (lighter 0), mixed towards white by that many percent
// (lighter above 0) or towards black (lighter below 0).
struct Shade {
    BaseColour base;
    int lighter = 0;

    bool operator==(const Shade& other) const = default;
};

// The names in a UI theme file: "text_muted", "window_separator". Nothing for a name that is none of them.
QString baseColourKey(BaseColour base);
std::optional<BaseColour> baseColourFromKey(const QString& key);
QString colourRoleKey(ColourRole role);
std::optional<ColourRole> colourRoleFromKey(const QString& key);

// That shade of that colour.
QColor shaded(const QColor& base, int lighter);

// A role a program adds for its own parts, with its shade in the dark and in the light theme.
struct ProgramRole {
    QString name;
    Shade dark;
    Shade light;
};

// Adds a program's own group of roles, for every table, the ones made already included. A group added again replaces
// the earlier one. Read with ColourTable::colour(group, name).
void addColourGroup(const QString& group, const QList<ProgramRole>& roles);

// The colours of one theme: its base colours, and every role from its shade unless the role was given a colour alone.
class ColourTable
{
public:
    // The built-in themes, read from their UI theme files (ui_theme_file.h).
    static ColourTable dark();
    static ColourTable light();

    // A table with every base black and every role the background, to be filled from a UI theme file.
    explicit ColourTable(bool dark);

    bool isDark() const;

    QColor base(BaseColour base) const;
    // Every role made from this base follows, except a role given a colour alone.
    void setBase(BaseColour base, const QColor& colour);

    Shade shade(ColourRole role) const;
    // The role becomes this shade; a colour it was given alone stays until it is taken away.
    void setShade(ColourRole role, const Shade& shade);
    QColor colour(ColourRole role) const;
    // This role alone; nothing else changes. An invalid colour makes it follow its shade again.
    void setColour(ColourRole role, const QColor& colour);

    // A role of a program's own group (addColourGroup); an invalid colour for a role that was never added.
    QColor colour(const QString& group, const QString& name) const;
    void setColour(const QString& group, const QString& name, const QColor& colour);
    // The colours given alone to roles of a program's groups, by "group/name".
    const QHash<QString, QColor>& programColoursGivenAlone() const;

    // The palette of a window in these colours, and that of its menus and dropdown lists.
    QPalette palette() const;
    QPalette menuPalette() const;

    bool operator==(const ColourTable& other) const = default;

private:
    bool m_dark;
    std::array<QColor, baseColourCount> m_bases;
    std::array<Shade, colourRoleCount> m_shades;
    std::array<QColor, colourRoleCount> m_ownColours;
    QHash<QString, QColor> m_ownProgramColours;
};

} // namespace chrono
