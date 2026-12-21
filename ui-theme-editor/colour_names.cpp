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


#include "colour_names.h"

// --- Version ------------------------------------------------------------
// colour_names.cpp 3.1.48

// --- Version history ----------------------------------------------------
// v3.1.48: The rows Main menu and Menu dropdown, each with its text and a disabled one (D-037)
// v3.1.47: The ten rows of a slider (D-036)
// v3.1.46: The states of a tick box and a radio button, each on a row with its border; Line, strong (D-035)
// v3.1.45: The rows Header and Header alternate; no row borders; Icons and glyphs; RoleRow, rowOf and rowsOf (D-034)
// v3.1.44: The text of fields and the text of lists are separate roles, FieldText and ListText (D-033)
// v3.1.38: Disabled border, in the Button section after Border (D-026)
// v3.1.35: Sidebar, Preview, Group, List row and Menu bar background; Field background and List alternate row;
//          followedName
// v3.1.32: Toolbar background, Tab and Selected tab in "Window"; Button background removed;
//          Hover and Hover border in "Field and list", on one row
// v3.1.31: Selected and Selected border in "Field and list", on one row
// v3.1.29: The base boxes in the order Base colors, Lines, Text, Messages, Links, Accent
// v3.1.28: The base boxes Accent, Links and Messages; Critical, Information and Question
// v3.1.27: The Frames section
// v3.1.26: The base colour groups, Shadow and Gradient; the gradient rows; no edge roles; the circle roles
// v3.1.18: The code names of the roles; which roles are foreground colours
// v3.1.17: Text and background on one row; the background a text sits on, for its preview
// v3.1.14: The splitter dots and the preview tab and its arrow
// v3.1.13: Initial release: the names of the colours as the UI Theme Editor shows them

using chrono::BaseColour;
using chrono::ColourRole;

QString roleCodeName(ColourRole role)
{
    switch (role) {
    case ColourRole::WindowBackground: return QStringLiteral("WindowBackground");
    case ColourRole::SidebarBackground: return QStringLiteral("SidebarBackground");
    case ColourRole::PreviewBackground: return QStringLiteral("PreviewBackground");
    case ColourRole::GroupBackground: return QStringLiteral("GroupBackground");
    case ColourRole::ListRowBackground: return QStringLiteral("ListRowBackground");
    case ColourRole::MenuBarText: return QStringLiteral("MenuBarText");
    case ColourRole::MenuBarBackground: return QStringLiteral("MenuBarBackground");
    case ColourRole::MenuBarTextDisabled: return QStringLiteral("MenuBarTextDisabled");
    case ColourRole::WindowSeparator: return QStringLiteral("WindowSeparator");
    case ColourRole::SplitterBar: return QStringLiteral("SplitterBar");
    case ColourRole::SplitterGrip: return QStringLiteral("SplitterGrip");
    case ColourRole::PreviewTab: return QStringLiteral("PreviewTab");
    case ColourRole::PreviewTabArrow: return QStringLiteral("PreviewTabArrow");
    case ColourRole::ToolbarBackground: return QStringLiteral("ToolbarBackground");
    case ColourRole::Tab: return QStringLiteral("Tab");
    case ColourRole::SelectedTab: return QStringLiteral("SelectedTab");
    case ColourRole::GroupBorder: return QStringLiteral("GroupBorder");
    case ColourRole::Text: return QStringLiteral("Text");
    case ColourRole::FieldText: return QStringLiteral("FieldText");
    case ColourRole::ListText: return QStringLiteral("ListText");
    case ColourRole::TextPlaceholder: return QStringLiteral("TextPlaceholder");
    case ColourRole::TextSecondary: return QStringLiteral("TextSecondary");
    case ColourRole::TextDisabled: return QStringLiteral("TextDisabled");
    case ColourRole::TextAlarm: return QStringLiteral("TextAlarm");
    case ColourRole::TextLink: return QStringLiteral("TextLink");
    case ColourRole::TextVisited: return QStringLiteral("TextVisited");
    case ColourRole::SelectionBackground: return QStringLiteral("SelectionBackground");
    case ColourRole::SelectionText: return QStringLiteral("SelectionText");
    case ColourRole::FocusRing: return QStringLiteral("FocusRing");
    case ColourRole::ButtonTop: return QStringLiteral("ButtonTop");
    case ColourRole::ButtonBottom: return QStringLiteral("ButtonBottom");
    case ColourRole::ButtonPressed: return QStringLiteral("ButtonPressed");
    case ColourRole::ButtonBorder: return QStringLiteral("ButtonBorder");
    case ColourRole::DisabledBorder: return QStringLiteral("DisabledBorder");
    case ColourRole::ButtonText: return QStringLiteral("ButtonText");
    case ColourRole::CircleBackground: return QStringLiteral("CircleBackground");
    case ColourRole::CircleBorder: return QStringLiteral("CircleBorder");
    case ColourRole::FrameLight: return QStringLiteral("FrameLight");
    case ColourRole::FrameDark: return QStringLiteral("FrameDark");
    case ColourRole::FieldBackground: return QStringLiteral("FieldBackground");
    case ColourRole::FieldAlternateRow: return QStringLiteral("FieldAlternateRow");
    case ColourRole::FieldBorder: return QStringLiteral("FieldBorder");
    case ColourRole::ListBorder: return QStringLiteral("ListBorder");
    case ColourRole::GroupRowBackground: return QStringLiteral("GroupRowBackground");
    case ColourRole::SelectedFill: return QStringLiteral("SelectedFill");
    case ColourRole::HoverFill: return QStringLiteral("HoverFill");
    case ColourRole::HeaderText: return QStringLiteral("HeaderText");
    case ColourRole::HeaderTop: return QStringLiteral("HeaderTop");
    case ColourRole::HeaderBottom: return QStringLiteral("HeaderBottom");
    case ColourRole::HeaderAlternateText: return QStringLiteral("HeaderAlternateText");
    case ColourRole::HeaderAlternateTop: return QStringLiteral("HeaderAlternateTop");
    case ColourRole::HeaderAlternateBottom: return QStringLiteral("HeaderAlternateBottom");
    case ColourRole::HeaderBorder: return QStringLiteral("HeaderBorder");
    case ColourRole::TooltipBackground: return QStringLiteral("TooltipBackground");
    case ColourRole::TooltipText: return QStringLiteral("TooltipText");
    case ColourRole::MenuText: return QStringLiteral("MenuText");
    case ColourRole::MenuBackground: return QStringLiteral("MenuBackground");
    case ColourRole::MenuTextDisabled: return QStringLiteral("MenuTextDisabled");
    case ColourRole::ScrollbarGroove: return QStringLiteral("ScrollbarGroove");
    case ColourRole::ScrollbarHandle: return QStringLiteral("ScrollbarHandle");
    case ColourRole::ScrollbarHandleHover: return QStringLiteral("ScrollbarHandleHover");
    case ColourRole::SliderGroove: return QStringLiteral("SliderGroove");
    case ColourRole::SliderFill: return QStringLiteral("SliderFill");
    case ColourRole::SliderHandle: return QStringLiteral("SliderHandle");
    case ColourRole::SliderHandleBorder: return QStringLiteral("SliderHandleBorder");
    case ColourRole::SliderTick: return QStringLiteral("SliderTick");
    case ColourRole::SliderTickAlternate: return QStringLiteral("SliderTickAlternate");
    case ColourRole::SliderGrooveDisabled: return QStringLiteral("SliderGrooveDisabled");
    case ColourRole::SliderFillDisabled: return QStringLiteral("SliderFillDisabled");
    case ColourRole::SliderHandleDisabled: return QStringLiteral("SliderHandleDisabled");
    case ColourRole::SliderHandleBorderDisabled: return QStringLiteral("SliderHandleBorderDisabled");
    case ColourRole::SliderTickDisabled: return QStringLiteral("SliderTickDisabled");
    case ColourRole::SliderTickAlternateDisabled: return QStringLiteral("SliderTickAlternateDisabled");
    case ColourRole::RadioOffBackground: return QStringLiteral("RadioOffBackground");
    case ColourRole::RadioOffBorder: return QStringLiteral("RadioOffBorder");
    case ColourRole::RadioOnMark: return QStringLiteral("RadioOnMark");
    case ColourRole::RadioOnBackground: return QStringLiteral("RadioOnBackground");
    case ColourRole::RadioOnBorder: return QStringLiteral("RadioOnBorder");
    case ColourRole::RadioOffDisabledBackground: return QStringLiteral("RadioOffDisabledBackground");
    case ColourRole::RadioOffDisabledBorder: return QStringLiteral("RadioOffDisabledBorder");
    case ColourRole::RadioOnDisabledMark: return QStringLiteral("RadioOnDisabledMark");
    case ColourRole::RadioOnDisabledBackground: return QStringLiteral("RadioOnDisabledBackground");
    case ColourRole::RadioOnDisabledBorder: return QStringLiteral("RadioOnDisabledBorder");
    case ColourRole::TickOffBackground: return QStringLiteral("TickOffBackground");
    case ColourRole::TickOffBorder: return QStringLiteral("TickOffBorder");
    case ColourRole::TickOnMark: return QStringLiteral("TickOnMark");
    case ColourRole::TickOnBackground: return QStringLiteral("TickOnBackground");
    case ColourRole::TickOnBorder: return QStringLiteral("TickOnBorder");
    case ColourRole::TickOffDisabledBackground: return QStringLiteral("TickOffDisabledBackground");
    case ColourRole::TickOffDisabledBorder: return QStringLiteral("TickOffDisabledBorder");
    case ColourRole::TickOnDisabledMark: return QStringLiteral("TickOnDisabledMark");
    case ColourRole::TickOnDisabledBackground: return QStringLiteral("TickOnDisabledBackground");
    case ColourRole::TickOnDisabledBorder: return QStringLiteral("TickOnDisabledBorder");
    case ColourRole::Icon: return QStringLiteral("Icon");
    case ColourRole::MessageDanger: return QStringLiteral("MessageDanger");
    case ColourRole::KeyFree: return QStringLiteral("KeyFree");
    case ColourRole::KeyTaken: return QStringLiteral("KeyTaken");
    }
    return {};
}

bool isForeground(ColourRole role)
{
    // A text, or something drawn on top of something else: an icon, an arrow, dots, a slider's handle and tick marks.
    switch (role) {
    case ColourRole::Icon:
    case ColourRole::PreviewTabArrow:
    case ColourRole::SplitterGrip:
    case ColourRole::SliderTick:
    case ColourRole::SliderHandle:
    case ColourRole::SliderHandleBorder:
    case ColourRole::SliderTickAlternate:
    case ColourRole::SliderHandleDisabled:
    case ColourRole::SliderHandleBorderDisabled:
    case ColourRole::SliderTickDisabled:
    case ColourRole::SliderTickAlternateDisabled:
        return true;
    default:
        return backgroundOfText(role).has_value();
    }
}

namespace {

// The rows that hold more than one role.
const QList<RoleRow>& sharedRows()
{
    static const QList<RoleRow> rows{
        {QStringLiteral("Selection"), {ColourRole::SelectionText}, {ColourRole::SelectionBackground}},
        {QStringLiteral("Tooltip"), {ColourRole::TooltipText}, {ColourRole::TooltipBackground}},
        {QStringLiteral("Main menu"), {ColourRole::MenuBarText}, {ColourRole::MenuBarBackground}},
        {QStringLiteral("Menu dropdown"), {ColourRole::MenuText}, {ColourRole::MenuBackground}},
        {QStringLiteral("Gradient"), {}, {ColourRole::ButtonTop, ColourRole::ButtonBottom}},
        {QStringLiteral("Header"), {ColourRole::HeaderText}, {ColourRole::HeaderTop, ColourRole::HeaderBottom}},
        {QStringLiteral("Header alternate"),
         {ColourRole::HeaderAlternateText},
         {ColourRole::HeaderAlternateTop, ColourRole::HeaderAlternateBottom}},
        {QStringLiteral("Slider"), {ColourRole::SliderFill}, {ColourRole::SliderGroove}},
        {QStringLiteral("Slider disabled"), {ColourRole::SliderFillDisabled}, {ColourRole::SliderGrooveDisabled}},
        {QStringLiteral("Not selected"), {}, {ColourRole::RadioOffBackground}, {ColourRole::RadioOffBorder}},
        {QStringLiteral("Selected"), {ColourRole::RadioOnMark}, {ColourRole::RadioOnBackground}, {ColourRole::RadioOnBorder}},
        {QStringLiteral("Not selected disabled"), {}, {ColourRole::RadioOffDisabledBackground}, {ColourRole::RadioOffDisabledBorder}},
        {QStringLiteral("Selected disabled"), {ColourRole::RadioOnDisabledMark}, {ColourRole::RadioOnDisabledBackground}, {ColourRole::RadioOnDisabledBorder}},
        {QStringLiteral("Not ticked"), {}, {ColourRole::TickOffBackground}, {ColourRole::TickOffBorder}},
        {QStringLiteral("Ticked"), {ColourRole::TickOnMark}, {ColourRole::TickOnBackground}, {ColourRole::TickOnBorder}},
        {QStringLiteral("Not ticked disabled"), {}, {ColourRole::TickOffDisabledBackground}, {ColourRole::TickOffDisabledBorder}},
        {QStringLiteral("Ticked disabled"), {ColourRole::TickOnDisabledMark}, {ColourRole::TickOnDisabledBackground}, {ColourRole::TickOnDisabledBorder}},
    };
    return rows;
}

} // namespace

QList<ColourRole> RoleRow::roles() const
{
    return foreground + background + border;
}

RoleRow rowOf(ColourRole role)
{
    for (const RoleRow& row : sharedRows()) {
        if (row.roles().contains(role))
            return row;
    }
    if (isForeground(role))
        return {roleName(role), {role}, {}};
    return {roleName(role), {}, {role}};
}

QList<RoleRow> rowsOf(const QList<ColourRole>& roles)
{
    QList<RoleRow> rows;
    QList<ColourRole> placed;
    for (const ColourRole role : roles) {
        if (placed.contains(role))
            continue;
        rows.append(rowOf(role));
        placed.append(rows.constLast().roles());
    }
    return rows;
}

std::optional<ColourRole> backgroundOfText(ColourRole role)
{
    switch (role) {
    case ColourRole::Text:
    case ColourRole::TextSecondary:
    case ColourRole::TextDisabled:
    case ColourRole::TextAlarm:
    case ColourRole::TextLink:
    case ColourRole::TextVisited:
        return ColourRole::WindowBackground;
    case ColourRole::FieldText:
    case ColourRole::TextPlaceholder:
        return ColourRole::FieldBackground;
    case ColourRole::ListText:
        return ColourRole::ListRowBackground;
    // The text of a button, shown on the button's top colour.
    case ColourRole::ButtonText:
        return ColourRole::ButtonTop;
    case ColourRole::SelectionText:
        return ColourRole::SelectionBackground;
    case ColourRole::TooltipText:
        return ColourRole::TooltipBackground;
    case ColourRole::MenuBarText:
    case ColourRole::MenuBarTextDisabled:
        return ColourRole::MenuBarBackground;
    case ColourRole::MenuText:
    case ColourRole::MenuTextDisabled:
        return ColourRole::MenuBackground;
    // The text of a header, shown on the top of its gradient.
    case ColourRole::HeaderText:
        return ColourRole::HeaderTop;
    case ColourRole::HeaderAlternateText:
        return ColourRole::HeaderAlternateTop;
    default:
        return std::nullopt;
    }
}

QList<RoleGroup> roleGroups()
{
    return {
        {QStringLiteral("Window"), {ColourRole::WindowBackground, ColourRole::SidebarBackground, ColourRole::WindowSeparator,
          ColourRole::SplitterBar, ColourRole::SplitterGrip, ColourRole::PreviewTab, ColourRole::PreviewTabArrow,
          ColourRole::PreviewBackground, ColourRole::ToolbarBackground, ColourRole::Tab, ColourRole::SelectedTab}},
        {QStringLiteral("Settings group"), {ColourRole::GroupBackground, ColourRole::GroupBorder}},
        {QStringLiteral("Text"),
         {ColourRole::Text, ColourRole::FieldText, ColourRole::ListText, ColourRole::TextPlaceholder, ColourRole::TextSecondary,
          ColourRole::TextDisabled, ColourRole::TextAlarm, ColourRole::TextLink, ColourRole::TextVisited}},
        {QStringLiteral("Selection and focus"),
         {ColourRole::SelectionBackground, ColourRole::SelectionText, ColourRole::FocusRing}},
        {QStringLiteral("Button"),
         {ColourRole::ButtonTop, ColourRole::ButtonBottom, ColourRole::ButtonPressed,
          ColourRole::ButtonBorder, ColourRole::DisabledBorder, ColourRole::ButtonText, ColourRole::CircleBackground,
          ColourRole::CircleBorder}},
        {QStringLiteral("Field and list"),
         {ColourRole::FieldBackground, ColourRole::ListRowBackground, ColourRole::FieldAlternateRow, ColourRole::FieldBorder, ColourRole::ListBorder,
          ColourRole::GroupRowBackground, ColourRole::SelectedFill, ColourRole::HoverFill}},
        {QStringLiteral("List header"),
         {ColourRole::HeaderText, ColourRole::HeaderTop, ColourRole::HeaderBottom, ColourRole::HeaderAlternateText,
          ColourRole::HeaderAlternateTop, ColourRole::HeaderAlternateBottom, ColourRole::HeaderBorder}},
        {QStringLiteral("Tooltip and menu"),
         {ColourRole::TooltipBackground, ColourRole::TooltipText, ColourRole::MenuBarText,
          ColourRole::MenuBarBackground, ColourRole::MenuBarTextDisabled, ColourRole::MenuText, ColourRole::MenuBackground,
          ColourRole::MenuTextDisabled}},
        {QStringLiteral("Scroll bar"),
         {ColourRole::ScrollbarGroove, ColourRole::ScrollbarHandle, ColourRole::ScrollbarHandleHover}},
        {QStringLiteral("Slider"),
         {ColourRole::SliderFill, ColourRole::SliderGroove, ColourRole::SliderHandle,
          ColourRole::SliderHandleBorder, ColourRole::SliderTick, ColourRole::SliderTickAlternate,
          ColourRole::SliderFillDisabled, ColourRole::SliderGrooveDisabled, ColourRole::SliderHandleDisabled,
          ColourRole::SliderHandleBorderDisabled, ColourRole::SliderTickDisabled, ColourRole::SliderTickAlternateDisabled}},
        {QStringLiteral("Tick box and radio"),
         {ColourRole::RadioOffBackground, ColourRole::RadioOffBorder, ColourRole::RadioOnMark, ColourRole::RadioOnBackground,
          ColourRole::RadioOnBorder, ColourRole::RadioOffDisabledBackground, ColourRole::RadioOffDisabledBorder, ColourRole::RadioOnDisabledMark,
          ColourRole::RadioOnDisabledBackground, ColourRole::RadioOnDisabledBorder, ColourRole::TickOffBackground, ColourRole::TickOffBorder,
          ColourRole::TickOnMark, ColourRole::TickOnBackground, ColourRole::TickOnBorder, ColourRole::TickOffDisabledBackground,
          ColourRole::TickOffDisabledBorder, ColourRole::TickOnDisabledMark, ColourRole::TickOnDisabledBackground, ColourRole::TickOnDisabledBorder}},
        {QStringLiteral("Icons and glyphs"), {ColourRole::Icon}},
        {QStringLiteral("Messages and keys"), {ColourRole::MessageDanger, ColourRole::KeyFree, ColourRole::KeyTaken}},
        {QStringLiteral("Frames"), {ColourRole::FrameLight, ColourRole::FrameDark}},
    };
}

QString roleName(ColourRole role)
{
    switch (role) {
    case ColourRole::WindowBackground: return QStringLiteral("Background");
    case ColourRole::SidebarBackground: return QStringLiteral("Sidebar background");
    case ColourRole::PreviewBackground: return QStringLiteral("Preview background");
    case ColourRole::GroupBackground: return QStringLiteral("Group background");
    case ColourRole::ListRowBackground: return QStringLiteral("List row background");
    case ColourRole::MenuBarText: return QStringLiteral("Main menu text");
    case ColourRole::MenuBarBackground: return QStringLiteral("Main menu background");
    case ColourRole::MenuBarTextDisabled: return QStringLiteral("Main menu disabled");
    case ColourRole::WindowSeparator: return QStringLiteral("Separator");
    case ColourRole::SplitterBar: return QStringLiteral("Splitter bar");
    case ColourRole::SplitterGrip: return QStringLiteral("Splitter dots");
    case ColourRole::PreviewTab: return QStringLiteral("Preview tab");
    case ColourRole::PreviewTabArrow: return QStringLiteral("Preview tab arrow");
    case ColourRole::ToolbarBackground: return QStringLiteral("Toolbar background");
    case ColourRole::Tab: return QStringLiteral("Tab");
    case ColourRole::SelectedTab: return QStringLiteral("Selected tab");
    case ColourRole::GroupBorder: return QStringLiteral("Border");
    case ColourRole::Text: return QStringLiteral("Normal");
    case ColourRole::FieldText: return QStringLiteral("In fields");
    case ColourRole::ListText: return QStringLiteral("In lists");
    case ColourRole::TextPlaceholder: return QStringLiteral("Placeholder");
    case ColourRole::TextSecondary: return QStringLiteral("Secondary (grey)");
    case ColourRole::TextDisabled: return QStringLiteral("Disabled");
    case ColourRole::TextAlarm: return QStringLiteral("Alarm");
    case ColourRole::TextLink: return QStringLiteral("Link");
    case ColourRole::TextVisited: return QStringLiteral("Visited link");
    case ColourRole::SelectionBackground: return QStringLiteral("Selection background");
    case ColourRole::SelectionText: return QStringLiteral("Selection text");
    case ColourRole::FocusRing: return QStringLiteral("Focus and hover outline");
    case ColourRole::ButtonTop: return QStringLiteral("Top");
    case ColourRole::ButtonBottom: return QStringLiteral("Bottom");
    case ColourRole::ButtonPressed: return QStringLiteral("Pressed");
    case ColourRole::ButtonBorder: return QStringLiteral("Border");
    case ColourRole::DisabledBorder: return QStringLiteral("Disabled border");
    case ColourRole::ButtonText: return QStringLiteral("Text");
    case ColourRole::CircleBackground: return QStringLiteral("Circle background");
    case ColourRole::CircleBorder: return QStringLiteral("Circle border");
    case ColourRole::FrameLight: return QStringLiteral("Light side");
    case ColourRole::FrameDark: return QStringLiteral("Dark side");
    case ColourRole::FieldBackground: return QStringLiteral("Field background");
    case ColourRole::FieldAlternateRow: return QStringLiteral("List alternate row");
    case ColourRole::FieldBorder: return QStringLiteral("Field border");
    case ColourRole::ListBorder: return QStringLiteral("List border");
    case ColourRole::GroupRowBackground: return QStringLiteral("Group row background");
    case ColourRole::SelectedFill: return QStringLiteral("Selected");
    case ColourRole::HoverFill: return QStringLiteral("Hover");
    case ColourRole::HeaderText: return QStringLiteral("Header text");
    case ColourRole::HeaderTop: return QStringLiteral("Header top");
    case ColourRole::HeaderBottom: return QStringLiteral("Header bottom");
    case ColourRole::HeaderAlternateText: return QStringLiteral("Header alternate text");
    case ColourRole::HeaderAlternateTop: return QStringLiteral("Header alternate top");
    case ColourRole::HeaderAlternateBottom: return QStringLiteral("Header alternate bottom");
    case ColourRole::HeaderBorder: return QStringLiteral("Border");
    case ColourRole::TooltipBackground: return QStringLiteral("Tooltip background");
    case ColourRole::TooltipText: return QStringLiteral("Tooltip text");
    case ColourRole::MenuText: return QStringLiteral("Menu dropdown text");
    case ColourRole::MenuBackground: return QStringLiteral("Menu dropdown background");
    case ColourRole::MenuTextDisabled: return QStringLiteral("Menu dropdown disabled");
    case ColourRole::ScrollbarGroove: return QStringLiteral("Groove");
    case ColourRole::ScrollbarHandle: return QStringLiteral("Handle");
    case ColourRole::ScrollbarHandleHover: return QStringLiteral("Handle under the mouse");
    case ColourRole::SliderFill: return QStringLiteral("Slider foreground");
    case ColourRole::SliderGroove: return QStringLiteral("Slider background");
    case ColourRole::SliderHandle: return QStringLiteral("Slider handle");
    case ColourRole::SliderHandleBorder: return QStringLiteral("Slider handle border");
    case ColourRole::SliderTick: return QStringLiteral("Tick marks");
    case ColourRole::SliderTickAlternate: return QStringLiteral("Tick marks alternate");
    case ColourRole::SliderFillDisabled: return QStringLiteral("Slider foreground disabled");
    case ColourRole::SliderGrooveDisabled: return QStringLiteral("Slider background disabled");
    case ColourRole::SliderHandleDisabled: return QStringLiteral("Slider handle disabled");
    case ColourRole::SliderHandleBorderDisabled: return QStringLiteral("Slider handle border disabled");
    case ColourRole::SliderTickDisabled: return QStringLiteral("Tick marks disabled");
    case ColourRole::SliderTickAlternateDisabled: return QStringLiteral("Tick marks alternate disabled");
    case ColourRole::RadioOffBackground: return QStringLiteral("Not selected background");
    case ColourRole::RadioOffBorder: return QStringLiteral("Not selected border");
    case ColourRole::RadioOnMark: return QStringLiteral("Selected mark");
    case ColourRole::RadioOnBackground: return QStringLiteral("Selected background");
    case ColourRole::RadioOnBorder: return QStringLiteral("Selected border");
    case ColourRole::RadioOffDisabledBackground: return QStringLiteral("Not selected disabled background");
    case ColourRole::RadioOffDisabledBorder: return QStringLiteral("Not selected disabled border");
    case ColourRole::RadioOnDisabledMark: return QStringLiteral("Selected disabled mark");
    case ColourRole::RadioOnDisabledBackground: return QStringLiteral("Selected disabled background");
    case ColourRole::RadioOnDisabledBorder: return QStringLiteral("Selected disabled border");
    case ColourRole::TickOffBackground: return QStringLiteral("Not ticked background");
    case ColourRole::TickOffBorder: return QStringLiteral("Not ticked border");
    case ColourRole::TickOnMark: return QStringLiteral("Ticked mark");
    case ColourRole::TickOnBackground: return QStringLiteral("Ticked background");
    case ColourRole::TickOnBorder: return QStringLiteral("Ticked border");
    case ColourRole::TickOffDisabledBackground: return QStringLiteral("Not ticked disabled background");
    case ColourRole::TickOffDisabledBorder: return QStringLiteral("Not ticked disabled border");
    case ColourRole::TickOnDisabledMark: return QStringLiteral("Ticked disabled mark");
    case ColourRole::TickOnDisabledBackground: return QStringLiteral("Ticked disabled background");
    case ColourRole::TickOnDisabledBorder: return QStringLiteral("Ticked disabled border");
    case ColourRole::Icon: return QStringLiteral("Icons and glyphs");
    case ColourRole::MessageDanger: return QStringLiteral("Danger");
    case ColourRole::KeyFree: return QStringLiteral("Key that can be taken (orange)");
    case ColourRole::KeyTaken: return QStringLiteral("Key in use (red)");
    }
    return {};
}

QString followedName(ColourRole role)
{
    // The name of its row; a name that only reads in its group has the group's in front: "Window background".
    if (role != ColourRole::WindowBackground && role != ColourRole::TextDisabled)
        return rowOf(role).name;
    for (const RoleGroup& group : roleGroups()) {
        if (group.roles.contains(role))
            return group.name + u' ' + roleName(role).toLower();
    }
    return roleName(role);
}

QString baseColourName(BaseColour base)
{
    switch (base) {
    case BaseColour::Shadow: return QStringLiteral("Shadow");
    case BaseColour::Surface: return QStringLiteral("Surface");
    case BaseColour::Background: return QStringLiteral("Background");
    case BaseColour::Raised: return QStringLiteral("Raised");
    case BaseColour::GradientTop: return QStringLiteral("Gradient top");
    case BaseColour::GradientBottom: return QStringLiteral("Gradient bottom");
    case BaseColour::Text: return QStringLiteral("Text");
    case BaseColour::TextMuted: return QStringLiteral("Text, muted");
    case BaseColour::TextDisabled: return QStringLiteral("Text, disabled");
    case BaseColour::Line: return QStringLiteral("Line");
    case BaseColour::LineSoft: return QStringLiteral("Line, soft");
    case BaseColour::LineStrong: return QStringLiteral("Line, strong");
    case BaseColour::Accent: return QStringLiteral("Accent");
    case BaseColour::Link: return QStringLiteral("Link");
    case BaseColour::Visited: return QStringLiteral("Visited");
    case BaseColour::Warning: return QStringLiteral("Warning");
    case BaseColour::Critical: return QStringLiteral("Critical");
    case BaseColour::Information: return QStringLiteral("Information");
    case BaseColour::Question: return QStringLiteral("Question");
    }
    return {};
}

QList<BaseGroup> baseGroups()
{
    return {
        {QStringLiteral("Base colors"),
         {BaseColour::Shadow, BaseColour::Surface, BaseColour::Background, BaseColour::Raised, BaseColour::GradientTop}},
        {QStringLiteral("Lines"), {BaseColour::LineSoft, BaseColour::Line, BaseColour::LineStrong}},
        {QStringLiteral("Text"), {BaseColour::TextDisabled, BaseColour::TextMuted, BaseColour::Text}},
        {QStringLiteral("Messages"),
         {BaseColour::Information, BaseColour::Question, BaseColour::Warning, BaseColour::Critical}},
        {QStringLiteral("Links"), {BaseColour::Link, BaseColour::Visited}},
        {QStringLiteral("Accent"), {BaseColour::Accent}},
    };
}

std::optional<BaseColour> pairedBase(BaseColour top)
{
    if (top == BaseColour::GradientTop)
        return BaseColour::GradientBottom;
    return std::nullopt;
}

