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
#include <QTest>

// --- Version ------------------------------------------------------------
// test_colour_table.cpp 3.1.32

// --- Version history ----------------------------------------------------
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
    void theMessageColoursStartAsLinkAndAccent();
    void aSelectedRowStartsGreyInItsOwnColours();
    void theToolbarAndTheTabsStartOnTodaysColours();
};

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
        QCOMPARE(table.colour(role), own.isValid() ? own : table.base(baseOf(role)));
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
            const bool madeFromIt = baseOf(role) == base && !before.ownColour(role).isValid();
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
        for (const ColourRole other : everyRole())
            QCOMPARE(changed.colour(other), other == role ? unusual : before.colour(other));
        // The role keeps its own colour when its base changes, and follows its base again once given none.
        changed.setBase(baseOf(role), Qt::white);
        QCOMPARE(changed.colour(role), unusual);
        changed.setColour(role, QColor());
        QCOMPARE(changed.colour(role), QColor(Qt::white));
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
    QCOMPARE(ColourTable::dark().colour(ColourRole::SelectedBorder), QColor(0x2a, 0x36, 0x3d));
    QCOMPARE(ColourTable::light().colour(ColourRole::SelectedFill), QColor(0xdd, 0xe4, 0xe8));
    QCOMPARE(ColourTable::light().colour(ColourRole::SelectedBorder), QColor(0xc9, 0xd3, 0xd9));
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        QVERIFY(table.ownColour(ColourRole::SelectedFill).isValid());
        QVERIFY(table.ownColour(ColourRole::SelectedBorder).isValid());
    }
    QCOMPARE(colourRoleKey(ColourRole::SelectedFill), QStringLiteral("selected_fill"));
    QCOMPARE(colourRoleKey(ColourRole::SelectedBorder), QStringLiteral("selected_border"));
    // The slightly lighter grey of a selected row under the mouse, also its own colour.
    QCOMPARE(ColourTable::dark().colour(ColourRole::HoverFill), QColor(0x2a, 0x2d, 0x31));
    QCOMPARE(ColourTable::dark().colour(ColourRole::HoverBorder), QColor(0x3a, 0x3d, 0x41));
    QCOMPARE(ColourTable::light().colour(ColourRole::HoverFill), QColor(0xe8, 0xec, 0xef));
    QCOMPARE(ColourTable::light().colour(ColourRole::HoverBorder), QColor(0xd5, 0xda, 0xdd));
    for (const ColourTable& table : {ColourTable::dark(), ColourTable::light()}) {
        QVERIFY(table.ownColour(ColourRole::HoverFill).isValid());
        QVERIFY(table.ownColour(ColourRole::HoverBorder).isValid());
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
        QCOMPARE(palette.color(QPalette::Dark), table.base(BaseColour::Surface));
        QCOMPARE(palette.color(QPalette::Mid), table.base(BaseColour::Background));
        QCOMPARE(palette.color(QPalette::Button), table.base(BaseColour::Raised));
        QCOMPARE(palette.color(QPalette::Midlight), table.base(BaseColour::GradientBottom));
        QCOMPARE(palette.color(QPalette::Light), table.base(BaseColour::GradientTop));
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

QTEST_GUILESS_MAIN(TestColourTable)
#include "test_colour_table.moc"
