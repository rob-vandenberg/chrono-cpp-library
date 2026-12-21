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

#include <QPalette>
#include <QSet>
#include <QTest>

// --- Version ------------------------------------------------------------
// test_colour_table.cpp 4.0.51

// --- Version history ----------------------------------------------------
// v4.0.51: The shades and gradients; only buttons and column headers follow a gradient (D-044)
// v3.1.49: Group title, the pressed and the disabled colours of a button (D-041, D-042)
// v3.1.48: The text colours of the menu bar and of menus (D-037)
// v3.1.47: The parts of a slider (D-036)
// v3.1.46: The states of a tick box and a radio button; Line, strong (D-035)
// v3.1.45: The header colours, the same in both kinds; no row borders (D-034)
// v3.1.38: The disabled border's base
// v3.1.35: The four backgrounds start different; Group background follows Window background; the bases of their
//          kind; Qt's Base is the list row background
// v3.1.32: The toolbar and the tabs start on today's colours; Hover starts on its own colours
// v3.1.31: A selected row starts grey, in its own colours
// v3.1.28: Critical; Information starts as Link and Question as Accent
// v3.1.26: No shades: a fixed base per role and own colours; the palette from the base colours
// v3.0.12: Initial release: the colour table of UI theme part 2, base colours and the roles made from them

using namespace chrono;

namespace {

const QColor unusual(0x12, 0x34, 0x56);

QList<ColourRole> everyRole()
{
    QList<ColourRole> roles;
    for (int i = 0; i < colourRoleCount; ++i)
        roles.append(static_cast<ColourRole>(i));
    return roles;
}

QList<BaseColour> everyBase()
{
    QList<BaseColour> bases;
    for (int i = 0; i < baseColourCount; ++i)
        bases.append(static_cast<BaseColour>(i));
    return bases;
}

} // namespace

class TestColourTable : public QObject
{
    Q_OBJECT

private slots:
    void everyRoleIsItsBaseOrItsOwnColour_data();
    void everyRoleIsItsBaseOrItsOwnColour();
    void changingABaseChangesExactlyItsRoles_data();
    void changingABaseChangesExactlyItsRoles();
    void aRoleAloneChangesOnlyItself();
    void darkAndLightAreComplete();
    void theMergedColoursAreOne();
    void aProgramAddsItsOwnGroupOfRoles();
    void thePaletteTakesItsEdgesFromTheBaseColours();
    void onlyButtonsAndHeadersFollowAGradient();
    void theOldNamesOfTheShadesAreRead();
    void theMessageColoursStartAsLinkAndAccent();
    void aSelectedRowStartsGreyInItsOwnColours();
    void theToolbarAndTheTabsStartOnTodaysColours();
    void theFourBackgroundsStartDifferent_data();
    void theFourBackgroundsStartDifferent();
    void theGroupBackgroundFollowsTheWindowBackground();
    void theRolesFollowTheBasesOfTheirKind();
    void thePaletteBaseIsTheListRowBackground();
    void everyStateOfATickBoxFollowsTheSameColours();
    void thePartsOfASliderFollowEachOther();
    void menusHaveTextColoursOfTheirOwn();
};

void TestColourTable::theFourBackgroundsStartDifferent_data()
{
    QTest::addColumn<bool>("dark");
    QTest::newRow("dark") << true;
    QTest::newRow("light") << false;
}

void TestColourTable::theFourBackgroundsStartDifferent()
{
    // Fields, list rows, the sidebar and the details panel each start in a colour of their own; the menu bar is not
    // the window.
    QFETCH(bool, dark);
    const ColourTable table = dark ? ColourTable::dark() : ColourTable::light();
    const QList<ColourRole> four{ColourRole::FieldBackground, ColourRole::ListRowBackground, ColourRole::SidebarBackground,
                                 ColourRole::PreviewBackground};
    QSet<QRgb> seen;
    for (const ColourRole role : four) {
        seen.insert(table.colour(role).rgb());
    }
    QCOMPARE(seen.size(), four.size());
    QCOMPARE(baseOf(ColourRole::FieldBackground), BaseColour::Subdued);
    QCOMPARE(baseOf(ColourRole::ListRowBackground), BaseColour::Subdued);
    QCOMPARE(baseOf(ColourRole::SidebarBackground), BaseColour::Neutral);
    QCOMPARE(baseOf(ColourRole::PreviewBackground), BaseColour::Neutral);
    QCOMPARE(baseOf(ColourRole::MenuBarBackground), BaseColour::Present);
    // The disabled border starts softer than the border of an enabled button (D-026).
    QCOMPARE(baseOf(ColourRole::DisabledBorder), BaseColour::LineSoft);
    QCOMPARE(baseOf(ColourRole::ButtonBorder), BaseColour::Line);
    QVERIFY(ColourTable::dark().colour(ColourRole::DisabledBorder) != ColourTable::dark().colour(ColourRole::ButtonBorder));
    QVERIFY(ColourTable::light().colour(ColourRole::DisabledBorder) != ColourTable::light().colour(ColourRole::ButtonBorder));
    QVERIFY(table.colour(ColourRole::MenuBarBackground) != table.colour(ColourRole::WindowBackground));
}

void TestColourTable::theGroupBackgroundFollowsTheWindowBackground()
{
    // Unticked, Group background shows the window's colour, also a window colour of its own; ticked, its own.
    ColourTable table = ColourTable::dark();
    QCOMPARE(table.colour(ColourRole::GroupBackground), table.colour(ColourRole::WindowBackground));
    table.setColour(ColourRole::WindowBackground, unusual);
    QCOMPARE(table.colour(ColourRole::GroupBackground), unusual);
    table.setColour(ColourRole::GroupBackground, Qt::white);
    QCOMPARE(table.colour(ColourRole::GroupBackground), QColor(Qt::white));
    QCOMPARE(chrono::roleFollowed(ColourRole::GroupBackground), std::optional<ColourRole>(ColourRole::WindowBackground));
    QCOMPARE(chrono::roleFollowed(ColourRole::WindowBackground), std::nullopt);
}

void TestColourTable::theRolesFollowTheBasesOfTheirKind()
{
    QCOMPARE(baseOf(ColourRole::HeaderTop), BaseColour::GradientTop);
    QCOMPARE(baseOf(ColourRole::HeaderBottom), BaseColour::GradientBottom);
    // The alternate header follows the same gradient, and both texts the text; no built-in theme ticks them (D-034).
    QCOMPARE(baseOf(ColourRole::HeaderAlternateTop), BaseColour::GradientTop);
    QCOMPARE(baseOf(ColourRole::HeaderAlternateBottom), BaseColour::GradientBottom);
    QCOMPARE(baseOf(ColourRole::HeaderText), BaseColour::Text);
    QCOMPARE(baseOf(ColourRole::HeaderAlternateText), BaseColour::Text);
    QCOMPARE(colourRoleKey(ColourRole::HeaderText), QStringLiteral("header_text"));
    QCOMPARE(colourRoleKey(ColourRole::HeaderAlternateText), QStringLiteral("header_alternate_text"));
    QCOMPARE(colourRoleKey(ColourRole::HeaderAlternateTop), QStringLiteral("header_alternate_top"));
    QCOMPARE(colourRoleKey(ColourRole::HeaderAlternateBottom), QStringLiteral("header_alternate_bottom"));
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        for (const ColourRole role : {ColourRole::HeaderText, ColourRole::HeaderTop, ColourRole::HeaderBottom,
                                      ColourRole::HeaderAlternateText, ColourRole::HeaderAlternateTop,
                                      ColourRole::HeaderAlternateBottom})
            QVERIFY(!table.ownColour(role).isValid());
    }
    QCOMPARE(baseOf(ColourRole::WindowSeparator), BaseColour::LineSoft);
    QCOMPARE(baseOf(ColourRole::FrameLight), BaseColour::LineSoft);
    QCOMPARE(baseOf(ColourRole::Tab), BaseColour::Present);
    QCOMPARE(baseOf(ColourRole::SelectedTab), BaseColour::Featured);
    QCOMPARE(baseOf(ColourRole::GroupRowBackground), BaseColour::Prominent);
    QCOMPARE(baseOf(ColourRole::HoverFill), BaseColour::Highlight);
    QCOMPARE(baseOf(ColourRole::SelectedFill), BaseColour::Emphasized);
    QCOMPARE(baseOf(ColourRole::FieldAlternateRow), baseOf(ColourRole::ListRowBackground));
    QCOMPARE(baseOf(ColourRole::ListBorder), BaseColour::Line);
    QCOMPARE(baseOf(ColourRole::FrameDark), BaseColour::Shadow);
    QCOMPARE(baseOf(ColourRole::PreviewTab), BaseColour::Present);
    QCOMPARE(baseOf(ColourRole::SliderHandle), BaseColour::Featured);
    QCOMPARE(baseOf(ColourRole::KeyFree), BaseColour::Warning);
    // Unticked, the header is the gradient of the base colours.
    ColourTable table = ColourTable::dark();
    table.setColour(ColourRole::HeaderTop, QColor());
    table.setColour(ColourRole::HeaderBottom, QColor());
    QCOMPARE(table.colour(ColourRole::HeaderTop), table.base(BaseColour::GradientTop));
    QCOMPARE(table.colour(ColourRole::HeaderBottom), table.base(BaseColour::GradientBottom));
}

void TestColourTable::thePaletteBaseIsTheListRowBackground()
{
    ColourTable table = ColourTable::dark();
    table.setColour(ColourRole::ListRowBackground, unusual);
    QCOMPARE(table.palette().color(QPalette::Base), unusual);
    table.setColour(ColourRole::FieldBackground, Qt::white);
    QCOMPARE(table.palette().color(QPalette::Base), unusual);
}

void TestColourTable::everyRoleIsItsBaseOrItsOwnColour_data()
{
    QTest::addColumn<bool>("dark");
    QTest::newRow("dark") << true;
    QTest::newRow("light") << false;
}

void TestColourTable::everyRoleIsItsBaseOrItsOwnColour()
{
    QFETCH(bool, dark);
    const ColourTable table = dark ? ColourTable::dark() : ColourTable::light();
    for (const ColourRole role : everyRole()) {
        const QColor own = table.ownColour(role);
        const std::optional<ColourRole> followed = chrono::roleFollowed(role);
        QCOMPARE(table.colour(role), own.isValid() ? own : followed ? table.colour(*followed) : table.base(baseOf(role)));
    }
}

void TestColourTable::changingABaseChangesExactlyItsRoles_data()
{
    everyRoleIsItsBaseOrItsOwnColour_data();
}

void TestColourTable::changingABaseChangesExactlyItsRoles()
{
    QFETCH(bool, dark);
    const ColourTable before = dark ? ColourTable::dark() : ColourTable::light();
    for (const BaseColour base : everyBase()) {
        ColourTable changed = before;
        changed.setBase(base, unusual);
        QCOMPARE(changed.base(base), unusual);
        for (const ColourRole role : everyRole()) {
            const std::optional<ColourRole> followed = chrono::roleFollowed(role);
            const bool fromItsSource = followed ? changed.colour(*followed) != before.colour(*followed) : baseOf(role) == base;
            const bool madeFromIt = fromItsSource && !before.ownColour(role).isValid();
            QCOMPARE(changed.colour(role) != before.colour(role), madeFromIt);
        }
    }
}

void TestColourTable::aRoleAloneChangesOnlyItself()
{
    const ColourTable before = ColourTable::dark();
    for (const ColourRole role : everyRole()) {
        ColourTable changed = before;
        changed.setColour(role, unusual);
        // Only the role itself changes, and a role that follows it without an own colour (Group background), also by way
        // of another one (the disabled filled part of a slider).
        for (const ColourRole other : everyRole()) {
            std::optional<ColourRole> source = other;
            while (source && source != role)
                source = before.ownColour(*source).isValid() ? std::nullopt : chrono::roleFollowed(*source);
            const bool follows = source == role;
            QCOMPARE(changed.colour(other), other == role || follows ? unusual : before.colour(other));
        }
        // The role keeps its own colour when its base changes, and follows its base (or its role) again once given none.
        changed.setBase(baseOf(role), Qt::white);
        QCOMPARE(changed.colour(role), unusual);
        changed.setColour(role, QColor());
        const std::optional<ColourRole> followed = chrono::roleFollowed(role);
        QCOMPARE(changed.colour(role), followed ? changed.colour(*followed) : QColor(Qt::white));
    }
}

void TestColourTable::darkAndLightAreComplete()
{
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        for (const BaseColour base : everyBase())
            QVERIFY(table.base(base).isValid());
        for (const ColourRole role : everyRole())
            QVERIFY(table.colour(role).isValid());
    }
    QVERIFY(ColourTable::dark().isDark());
    QVERIFY(!ColourTable::light().isDark());
    QVERIFY(ColourTable::dark().colour(ColourRole::WindowBackground).lightness()
            < ColourTable::light().colour(ColourRole::WindowBackground).lightness());
}

void TestColourTable::theMergedColoursAreOne()
{
    // The alarm text is the danger red, and in the dark theme the scroll bar handle, the slider groove and its tick
    // marks are the line colour.
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()})
        QCOMPARE(table.colour(ColourRole::TextAlarm), table.base(BaseColour::Critical));
    const ColourTable dark = ColourTable::dark();
    for (const ColourRole role : {ColourRole::ScrollbarHandle, ColourRole::SliderGroove, ColourRole::SliderTick})
        QCOMPARE(dark.colour(role), dark.base(BaseColour::Line));
}

void TestColourTable::theMessageColoursStartAsLinkAndAccent()
{
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        QCOMPARE(table.base(BaseColour::Information), table.base(BaseColour::Link));
        QCOMPARE(table.base(BaseColour::Question), table.base(BaseColour::Accent));
        QCOMPARE(table.base(BaseColour::Critical), QColor(0xd9, 0x30, 0x2c));
    }
    QCOMPARE(baseColourKey(BaseColour::Critical), QStringLiteral("critical"));
    QCOMPARE(baseColourFromKey(QStringLiteral("danger")), BaseColour::Critical);
}

void TestColourTable::aSelectedRowStartsGreyInItsOwnColours()
{
    // The grey of a selected row that is not the focused row, its own colour in both themes.
    QCOMPARE(ColourTable::dark().colour(ColourRole::SelectedFill), QColor(0x23, 0x30, 0x35));
    QCOMPARE(ColourTable::light().colour(ColourRole::SelectedFill), QColor(0xdd, 0xe4, 0xe8));
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        QVERIFY(table.ownColour(ColourRole::SelectedFill).isValid());
    }
    QCOMPARE(colourRoleKey(ColourRole::SelectedFill), QStringLiteral("selected_fill"));
    // No border around either (D-034).
    QVERIFY(!chrono::colourRoleFromKey(QStringLiteral("selected_border")));
    QVERIFY(!chrono::colourRoleFromKey(QStringLiteral("hover_border")));
    // The slightly lighter grey of a selected row under the mouse, also its own colour.
    QCOMPARE(ColourTable::dark().colour(ColourRole::HoverFill), QColor(0x2a, 0x2d, 0x31));
    QCOMPARE(ColourTable::light().colour(ColourRole::HoverFill), QColor(0xe8, 0xec, 0xef));
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        QVERIFY(table.ownColour(ColourRole::HoverFill).isValid());
    }
}

void TestColourTable::everyStateOfATickBoxFollowsTheSameColours()
{
    // Of a tick box and a radio button, in each state: the background, the border and the mark (D-035).
    for (const char* kind : {"radio", "tick"}) {
        for (const char* state : {"off", "on", "off_disabled", "on_disabled"}) {
            const QString start = QStringLiteral("%1_%2_").arg(QLatin1String(kind), QLatin1String(state));
            const std::optional<ColourRole> background = chrono::colourRoleFromKey(start + QStringLiteral("background"));
            const std::optional<ColourRole> border = chrono::colourRoleFromKey(start + QStringLiteral("border"));
            const std::optional<ColourRole> mark = chrono::colourRoleFromKey(start + QStringLiteral("mark"));
            QVERIFY(background && border);
            QCOMPARE(baseOf(*background), BaseColour::Subdued);
            QCOMPARE(baseOf(*border), BaseColour::LineStrong);
            QCOMPARE(mark.has_value(), QByteArray(state).startsWith("on"));
            if (mark)
                QCOMPARE(baseOf(*mark), QByteArray(state) == "on" ? BaseColour::Accent : BaseColour::TextDisabled);
            for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
                QVERIFY(!table.ownColour(*background).isValid() && !table.ownColour(*border).isValid());
                QVERIFY(!mark || !table.ownColour(*mark).isValid());
            }
        }
    }
    QCOMPARE(baseColourKey(BaseColour::LineStrong), QStringLiteral("line_strong"));
    QCOMPARE(ColourTable::dark().base(BaseColour::LineStrong), QColor(0x8d, 0x8f, 0x92));
    QCOMPARE(ColourTable::light().base(BaseColour::LineStrong), QColor(0x90, 0x91, 0x93));
    for (const char* old : {"indicator_border", "indicator_inside", "indicator_mark"})
        QVERIFY(!chrono::colourRoleFromKey(QLatin1String(old)));
}

void TestColourTable::thePartsOfASliderFollowEachOther()
{
    using enum ColourRole;
    QCOMPARE(baseOf(SliderHandleBorder), BaseColour::Line);
    QCOMPARE(chrono::roleFollowed(SliderHandleBorder), std::nullopt);
    const std::pair<ColourRole, ColourRole> followers[] = {
        {SliderTickAlternate, SliderTick},
        {SliderGrooveDisabled, SliderGroove},
        {SliderFillDisabled, SliderGrooveDisabled},
        {SliderHandleDisabled, SliderHandle},
        {SliderHandleBorderDisabled, SliderHandleBorder},
        {SliderTickDisabled, SliderTick},
        {SliderTickAlternateDisabled, SliderTickDisabled},
    };
    for (const auto& [role, followed] : followers) {
        QCOMPARE(chrono::roleFollowed(role), std::optional<ColourRole>(followed));
        for (ColourTable table : {ColourTable::dark(), ColourTable::light()}) {
            QVERIFY(!table.ownColour(role).isValid());
            table.setColour(followed, unusual);
            QCOMPARE(table.colour(role), unusual);
        }
    }
    // Along the whole chain: the groove's colour reaches the disabled filled part, the marks' the disabled larger mark.
    ColourTable table = ColourTable::dark();
    table.setColour(SliderGroove, unusual);
    table.setColour(SliderTick, Qt::white);
    QCOMPARE(table.colour(SliderFillDisabled), unusual);
    QCOMPARE(table.colour(SliderTickAlternateDisabled), QColor(Qt::white));
    QCOMPARE(colourRoleKey(SliderHandleBorder), QStringLiteral("slider_handle_border"));
    QCOMPARE(colourRoleKey(SliderTickAlternate), QStringLiteral("slider_tick_alternate"));
    QCOMPARE(colourRoleKey(SliderTickAlternateDisabled), QStringLiteral("slider_tick_alternate_disabled"));
    // The light theme's Slider row has both its colours, the filled part the one of Accent.
    QCOMPARE(ColourTable::light().ownColour(SliderFill), ColourTable::light().base(BaseColour::Accent));
    QVERIFY(ColourTable::light().ownColour(SliderGroove).isValid());
    QVERIFY(!ColourTable::dark().ownColour(SliderFill).isValid() && !ColourTable::dark().ownColour(SliderGroove).isValid());
}

void TestColourTable::menusHaveTextColoursOfTheirOwn()
{
    using enum ColourRole;
    for (const ColourRole role : {MenuBarText, MenuText}) {
        QCOMPARE(baseOf(role), BaseColour::Text);
        QCOMPARE(chrono::roleFollowed(role), std::nullopt);
    }
    for (const ColourRole role : {MenuBarTextDisabled, MenuTextDisabled}) {
        QCOMPARE(chrono::roleFollowed(role), std::optional<ColourRole>(TextDisabled));
        for (ColourTable table : {ColourTable::dark(), ColourTable::light()}) {
            QVERIFY(!table.ownColour(role).isValid());
            table.setColour(TextDisabled, unusual);
            QCOMPARE(table.colour(role), unusual);
        }
    }
    // Group title and the text of a disabled button, unticked in both built-in themes (D-041, D-042).
    const std::tuple<ColourRole, ColourRole, QString> following[] = {
        {GroupTitle, Text, QStringLiteral("group_title")},
        {ButtonTextDisabled, TextDisabled, QStringLiteral("button_text_disabled")},
    };
    for (const auto& [role, followed, key] : following) {
        QCOMPARE(chrono::roleFollowed(role), std::optional<ColourRole>(followed));
        QCOMPARE(colourRoleKey(role), key);
        for (ColourTable table : {ColourTable::dark(), ColourTable::light()}) {
            QVERIFY(!table.ownColour(role).isValid());
            QCOMPARE(table.colour(role), table.colour(followed));
            table.setColour(followed, unusual);
            QCOMPARE(table.colour(role), unusual);
        }
    }
    // The background of a disabled button has base colours of its own (D-044).
    QCOMPARE(chrono::roleFollowed(ButtonDisabledTop), std::nullopt);
    QCOMPARE(chrono::roleFollowed(ButtonDisabledBottom), std::nullopt);
    QCOMPARE(colourRoleKey(ButtonDisabledTop), QStringLiteral("button_disabled_top"));
    QCOMPARE(colourRoleKey(ButtonDisabledBottom), QStringLiteral("button_disabled_bottom"));
    // The bottom of a pressed button: the colour a pressed button had.
    QCOMPARE(colourRoleKey(ButtonPressedBottom), QStringLiteral("button_pressed_bottom"));
    QCOMPARE(ColourTable::dark().ownColour(ButtonPressedBottom), ColourTable::dark().ownColour(ButtonPressed));
    QCOMPARE(ColourTable::light().ownColour(ButtonPressedBottom), ColourTable::light().ownColour(ButtonPressed));
    QCOMPARE(colourRoleKey(MenuBarText), QStringLiteral("menu_bar_text"));
    QCOMPARE(colourRoleKey(MenuText), QStringLiteral("menu_text"));
    QCOMPARE(colourRoleKey(MenuBarTextDisabled), QStringLiteral("menu_bar_text_disabled"));
    QCOMPARE(colourRoleKey(MenuTextDisabled), QStringLiteral("menu_text_disabled"));
    // The light theme's Menu dropdown row has both its colours, the text the one of Text.
    QCOMPARE(ColourTable::light().ownColour(MenuText), ColourTable::light().base(BaseColour::Text));
    QVERIFY(!ColourTable::dark().ownColour(MenuText).isValid() && !ColourTable::dark().ownColour(MenuBarText).isValid());
    QVERIFY(!ColourTable::light().ownColour(MenuBarText).isValid());
    // The palette of menus and dropdown lists.
    ColourTable table = ColourTable::dark();
    table.setColour(MenuText, QColor(1, 2, 3));
    table.setColour(MenuTextDisabled, QColor(4, 5, 6));
    const QPalette menus = table.menuPalette();
    for (const QPalette::ColorRole role : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText}) {
        QCOMPARE(menus.color(QPalette::Active, role), QColor(1, 2, 3));
        QCOMPARE(menus.color(QPalette::Inactive, role), QColor(1, 2, 3));
        QCOMPARE(menus.color(QPalette::Disabled, role), QColor(4, 5, 6));
    }
}

void TestColourTable::theToolbarAndTheTabsStartOnTodaysColours()
{
    // The toolbar on the window colour, the tabs on the colours shown before they were flat; each its own colour.
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        QCOMPARE(table.colour(ColourRole::ToolbarBackground), table.colour(ColourRole::WindowBackground));
        for (const ColourRole role : {ColourRole::ToolbarBackground, ColourRole::Tab, ColourRole::SelectedTab})
            QVERIFY(table.ownColour(role).isValid());
    }
    QCOMPARE(ColourTable::dark().colour(ColourRole::Tab), QColor(0x33, 0x35, 0x39));
    QCOMPARE(ColourTable::dark().colour(ColourRole::SelectedTab), QColor(0x38, 0x3b, 0x3f));
    QCOMPARE(ColourTable::light().colour(ColourRole::Tab), QColor(0xec, 0xec, 0xec));
    QCOMPARE(ColourTable::light().colour(ColourRole::SelectedTab), QColor(0xff, 0xff, 0xff));
    QCOMPARE(colourRoleKey(ColourRole::ToolbarBackground), QStringLiteral("toolbar_background"));
    QCOMPARE(colourRoleKey(ColourRole::Tab), QStringLiteral("tab"));
    QCOMPARE(colourRoleKey(ColourRole::SelectedTab), QStringLiteral("selected_tab"));
}

void TestColourTable::aProgramAddsItsOwnGroupOfRoles()
{
    addColourGroup(QStringLiteral("search"), {{QStringLiteral("found"), BaseColour::Accent, QColor(), QColor(0x20, 0x40, 0x60)}});
    ColourTable dark = ColourTable::dark();
    const ColourTable light = ColourTable::light();
    QCOMPARE(dark.colour(QStringLiteral("search"), QStringLiteral("found")), dark.base(BaseColour::Accent));
    QCOMPARE(light.colour(QStringLiteral("search"), QStringLiteral("found")), QColor(0x20, 0x40, 0x60));
    QVERIFY(!dark.colour(QStringLiteral("search"), QStringLiteral("lost")).isValid());
    QVERIFY(!dark.colour(QStringLiteral("other"), QStringLiteral("found")).isValid());
    // It follows its base, and can be given a colour alone.
    dark.setBase(BaseColour::Accent, unusual);
    QCOMPARE(dark.colour(QStringLiteral("search"), QStringLiteral("found")), unusual);
    dark.setColour(QStringLiteral("search"), QStringLiteral("found"), Qt::red);
    QCOMPARE(dark.colour(QStringLiteral("search"), QStringLiteral("found")), QColor(Qt::red));
    QCOMPARE(dark.colour(ColourRole::FocusRing), unusual);
}

void TestColourTable::thePaletteTakesItsEdgesFromTheBaseColours()
{
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        const QPalette palette = table.palette();
        QCOMPARE(palette.color(QPalette::Shadow), table.base(BaseColour::Shadow));
        QCOMPARE(palette.color(QPalette::Dark), table.base(BaseColour::Subdued));
        QCOMPARE(palette.color(QPalette::Mid), table.base(BaseColour::Neutral));
        QCOMPARE(palette.color(QPalette::Button), table.base(BaseColour::Present));
        QCOMPARE(palette.color(QPalette::Midlight), table.base(BaseColour::LineSoft));
        QCOMPARE(palette.color(QPalette::Light), table.base(BaseColour::LineSoft));
        // The buttons follow the gradient.
        QCOMPARE(table.colour(ColourRole::ButtonTop), table.base(BaseColour::GradientTop));
        QCOMPARE(table.colour(ColourRole::ButtonBottom), table.base(BaseColour::GradientBottom));
    }
    QCOMPARE(ColourTable::dark().base(BaseColour::Shadow), QColor(0x00, 0x00, 0x00));
    QCOMPARE(ColourTable::dark().base(BaseColour::GradientTop), QColor(0x3c, 0x3f, 0x43));
    QCOMPARE(ColourTable::dark().base(BaseColour::GradientBottom), QColor(0x34, 0x37, 0x3a));
    QCOMPARE(ColourTable::light().base(BaseColour::GradientTop), QColor(0xfc, 0xfc, 0xfc));
    QCOMPARE(ColourTable::light().base(BaseColour::GradientBottom), QColor(0xf2, 0xf2, 0xf2));
}

void TestColourTable::onlyButtonsAndHeadersFollowAGradient()
{
    using enum ColourRole;
    // The gradients are for what has a gradient (D-044). Every base colour gets a colour no other has: what shows a
    // gradient's colour follows it.
    ColourTable table = ColourTable::dark();
    for (int i = 0; i < colourRoleCount; ++i)
        table.setColour(static_cast<ColourRole>(i), QColor());
    for (int i = 0; i < baseColourCount; ++i)
        table.setBase(static_cast<BaseColour>(i), QColor(200, 100, i + 1));
    const QList<std::pair<ColourRole, BaseColour>> gradients{
        {ButtonTop, BaseColour::GradientTop},
        {ButtonBottom, BaseColour::GradientBottom},
        {ButtonPressed, BaseColour::GradientPressedTop},
        {ButtonPressedBottom, BaseColour::GradientPressedBottom},
        {ButtonDisabledTop, BaseColour::GradientDisabledTop},
        {ButtonDisabledBottom, BaseColour::GradientDisabledBottom},
        {HeaderTop, BaseColour::GradientTop},
        {HeaderBottom, BaseColour::GradientBottom},
        {HeaderAlternateTop, BaseColour::GradientTop},
        {HeaderAlternateBottom, BaseColour::GradientBottom},
    };
    QList<QColor> colours;
    QList<ColourRole> roles;
    for (const auto& [role, base] : gradients) {
        QCOMPARE(table.colour(role), table.base(base));
        colours.append(table.base(base));
        roles.append(role);
    }
    for (int i = 0; i < colourRoleCount; ++i) {
        const auto role = static_cast<ColourRole>(i);
        if (!roles.contains(role))
            QVERIFY2(!colours.contains(table.colour(role)), qPrintable(colourRoleKey(role)));
    }
    for (const QPalette& palette : {table.palette(), table.listPalette(), table.menuPalette()}) {
        for (const QPalette::ColorGroup group : {QPalette::Active, QPalette::Inactive, QPalette::Disabled}) {
            for (int place = 0; place < QPalette::NColorRoles; ++place)
                QVERIFY2(!colours.contains(palette.color(group, static_cast<QPalette::ColorRole>(place))), qPrintable(QString::number(place)));
        }
    }
}

void TestColourTable::theOldNamesOfTheShadesAreRead()
{
    QCOMPARE(baseColourFromKey(QStringLiteral("surface")), BaseColour::Subdued);
    QCOMPARE(baseColourFromKey(QStringLiteral("background")), BaseColour::Neutral);
    QCOMPARE(baseColourFromKey(QStringLiteral("raised")), BaseColour::Present);
    QCOMPARE(baseColourCount, 27);
    for (int i = 0; i < baseColourCount; ++i)
        QCOMPARE(baseColourFromKey(baseColourKey(static_cast<BaseColour>(i))), static_cast<BaseColour>(i));
}

QTEST_GUILESS_MAIN(TestColourTable)
#include "test_colour_table.moc"
