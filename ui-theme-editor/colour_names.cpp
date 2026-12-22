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

#include "role_layout.h"

// --- Version ------------------------------------------------------------
// colour_names.cpp 4.0.69

// --- Version history ----------------------------------------------------
// v4.0.69: The eight shades of D-062
// v4.0.67: The base colour Success, between Question and Warning (D-059)
// v4.0.62: The Icon button in place of the round button (D-054)
// v4.0.52: baseRowName; followedName is gone (D-045)
// v4.0.51: The groups Shades and Gradients, and their names (D-044)
// v3.1.49: No punctuation in a name (D-040); a colour is named after its row; the sections and rows moved to role_layout.cpp (D-039)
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
    case ColourRole::GroupTitle: return QStringLiteral("GroupTitle");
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
    case ColourRole::ButtonPressedBottom: return QStringLiteral("ButtonPressedBottom");
    case ColourRole::ButtonDisabledTop: return QStringLiteral("ButtonDisabledTop");
    case ColourRole::ButtonDisabledBottom: return QStringLiteral("ButtonDisabledBottom");
    case ColourRole::ButtonBorder: return QStringLiteral("ButtonBorder");
    case ColourRole::DisabledBorder: return QStringLiteral("DisabledBorder");
    case ColourRole::ButtonText: return QStringLiteral("ButtonText");
    case ColourRole::ButtonTextDisabled: return QStringLiteral("ButtonTextDisabled");
    case ColourRole::IconButtonIcon: return QStringLiteral("IconButtonIcon");
    case ColourRole::IconButtonBackground: return QStringLiteral("IconButtonBackground");
    case ColourRole::IconButtonBorder: return QStringLiteral("IconButtonBorder");
    case ColourRole::IconButtonActiveIcon: return QStringLiteral("IconButtonActiveIcon");
    case ColourRole::IconButtonActiveBackground: return QStringLiteral("IconButtonActiveBackground");
    case ColourRole::IconButtonActiveBorder: return QStringLiteral("IconButtonActiveBorder");
    case ColourRole::IconButtonHoverIcon: return QStringLiteral("IconButtonHoverIcon");
    case ColourRole::IconButtonHoverBackground: return QStringLiteral("IconButtonHoverBackground");
    case ColourRole::IconButtonHoverBorder: return QStringLiteral("IconButtonHoverBorder");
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

std::optional<ColourRole> backgroundOfText(ColourRole role)
{
    switch (role) {
    case ColourRole::GroupTitle:
    case ColourRole::Text:
    case ColourRole::MessageDanger:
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
    case ColourRole::KeyFree:
    case ColourRole::KeyTaken:
        return ColourRole::ButtonTop;
    case ColourRole::ButtonTextDisabled:
        return ColourRole::ButtonDisabledTop;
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

QString roleName(ColourRole role)
{
    // The name of its row, and on a row of more than one colour which of them it is.
    const RoleRow row = rowOf(role);
    if (row.roles().size() == 1)
        return row.name;
    if (row.foreground.contains(role))
        return row.name + QStringLiteral(" foreground");
    if (row.border.contains(role))
        return row.name + QStringLiteral(" border");
    if (row.background.size() == 1)
        return row.name + QStringLiteral(" background");
    return row.name + (role == row.background.constFirst() ? QStringLiteral(" background top") : QStringLiteral(" background bottom"));
}

QString baseRowName(BaseColour base)
{
    QString name = baseColourName(base);
    if (pairedBase(base))
        name.chop(QStringLiteral(" top").size());
    return name;
}

QString baseColourName(BaseColour base)
{
    switch (base) {
    case BaseColour::Shadow: return QStringLiteral("Shadow");
    case BaseColour::Secluded: return QStringLiteral("Secluded");
    case BaseColour::Subdued: return QStringLiteral("Subdued");
    case BaseColour::Background: return QStringLiteral("Background");
    case BaseColour::Neutral: return QStringLiteral("Neutral");
    case BaseColour::Featured: return QStringLiteral("Featured");
    case BaseColour::Prominent: return QStringLiteral("Prominent");
    case BaseColour::Highlight: return QStringLiteral("Highlight");
    case BaseColour::GradientTop: return QStringLiteral("Gradient top");
    case BaseColour::GradientBottom: return QStringLiteral("Gradient bottom");
    case BaseColour::GradientPressedTop: return QStringLiteral("Gradient pressed top");
    case BaseColour::GradientPressedBottom: return QStringLiteral("Gradient pressed bottom");
    case BaseColour::GradientDisabledTop: return QStringLiteral("Gradient disabled top");
    case BaseColour::GradientDisabledBottom: return QStringLiteral("Gradient disabled bottom");
    case BaseColour::Text: return QStringLiteral("Text");
    case BaseColour::TextMuted: return QStringLiteral("Text muted");
    case BaseColour::TextDisabled: return QStringLiteral("Text disabled");
    case BaseColour::Line: return QStringLiteral("Line");
    case BaseColour::LineSoft: return QStringLiteral("Line soft");
    case BaseColour::LineStrong: return QStringLiteral("Line strong");
    case BaseColour::Accent: return QStringLiteral("Accent");
    case BaseColour::Link: return QStringLiteral("Link");
    case BaseColour::Visited: return QStringLiteral("Visited");
    case BaseColour::Warning: return QStringLiteral("Warning");
    case BaseColour::Critical: return QStringLiteral("Critical");
    case BaseColour::Information: return QStringLiteral("Information");
    case BaseColour::Question: return QStringLiteral("Question");
    case BaseColour::Success: return QStringLiteral("Success");
    }
    return {};
}

QList<BaseGroup> baseGroups()
{
    return {
        {QStringLiteral("Shades"),
         {BaseColour::Shadow, BaseColour::Secluded, BaseColour::Subdued, BaseColour::Background, BaseColour::Neutral,
          BaseColour::Featured, BaseColour::Prominent, BaseColour::Highlight}},
        {QStringLiteral("Gradients"),
         {BaseColour::GradientTop, BaseColour::GradientPressedTop, BaseColour::GradientDisabledTop}},
        {QStringLiteral("Lines"), {BaseColour::LineSoft, BaseColour::Line, BaseColour::LineStrong}},
        {QStringLiteral("Text"), {BaseColour::TextDisabled, BaseColour::TextMuted, BaseColour::Text}},
        {QStringLiteral("Messages"),
         {BaseColour::Information, BaseColour::Question, BaseColour::Success, BaseColour::Warning, BaseColour::Critical}},
        {QStringLiteral("Links"), {BaseColour::Link, BaseColour::Visited}},
        {QStringLiteral("Accent"), {BaseColour::Accent}},
    };
}

std::optional<BaseColour> pairedBase(BaseColour top)
{
    switch (top) {
    case BaseColour::GradientTop: return BaseColour::GradientBottom;
    case BaseColour::GradientPressedTop: return BaseColour::GradientPressedBottom;
    case BaseColour::GradientDisabledTop: return BaseColour::GradientDisabledBottom;
    default: return std::nullopt;
    }
}

