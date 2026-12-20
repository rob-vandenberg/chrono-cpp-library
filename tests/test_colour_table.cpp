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

#include <QTest>

// --- Version ------------------------------------------------------------
// test_colour_table.cpp 3.0.12

// --- Version history ----------------------------------------------------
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
    void everyRoleIsABaseOrAShadeOfOne_data();
    void everyRoleIsABaseOrAShadeOfOne();
    void changingABaseChangesExactlyItsRoles_data();
    void changingABaseChangesExactlyItsRoles();
    void aRoleAloneChangesOnlyItself();
    void darkAndLightAreComplete();
    void theMergedColoursAreOne();
    void aProgramAddsItsOwnGroupOfRoles();
};

void TestColourTable::everyRoleIsABaseOrAShadeOfOne_data()
{
    QTest::addColumn<bool>("dark");
    QTest::newRow("dark") << true;
    QTest::newRow("light") << false;
}

void TestColourTable::everyRoleIsABaseOrAShadeOfOne()
{
    QFETCH(bool, dark);
    const ColourTable table = dark ? ColourTable::dark() : ColourTable::light();
    for (const ColourRole role : everyRole()) {
        const Shade shade = table.shade(role);
        QVERIFY(shade.lighter > -100 && shade.lighter < 100);
        QCOMPARE(table.colour(role), shaded(table.base(shade.base), shade.lighter));
    }
}

void TestColourTable::changingABaseChangesExactlyItsRoles_data()
{
    everyRoleIsABaseOrAShadeOfOne_data();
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
            const bool madeFromIt = before.shade(role).base == base;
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
        // The role keeps its own colour when its base changes, and follows its shade again once given none.
        changed.setBase(before.shade(role).base, Qt::white);
        QCOMPARE(changed.colour(role), unusual);
        changed.setColour(role, QColor());
        QCOMPARE(changed.colour(role), shaded(Qt::white, before.shade(role).lighter));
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
        QCOMPARE(table.colour(ColourRole::TextAlarm), table.base(BaseColour::Danger));
    const ColourTable dark = ColourTable::dark();
    for (const ColourRole role : {ColourRole::ScrollbarHandle, ColourRole::SliderGroove, ColourRole::SliderTick})
        QCOMPARE(dark.colour(role), dark.base(BaseColour::Line));
}

void TestColourTable::aProgramAddsItsOwnGroupOfRoles()
{
    addColourGroup(QStringLiteral("search"), {{QStringLiteral("found"), {BaseColour::Accent, 0}, {BaseColour::Accent, -20}}});
    ColourTable dark = ColourTable::dark();
    const ColourTable light = ColourTable::light();
    QCOMPARE(dark.colour(QStringLiteral("search"), QStringLiteral("found")), dark.base(BaseColour::Accent));
    QCOMPARE(light.colour(QStringLiteral("search"), QStringLiteral("found")), shaded(light.base(BaseColour::Accent), -20));
    QVERIFY(!dark.colour(QStringLiteral("search"), QStringLiteral("lost")).isValid());
    QVERIFY(!dark.colour(QStringLiteral("other"), QStringLiteral("found")).isValid());
    // It follows its base, and can be given a colour alone.
    dark.setBase(BaseColour::Accent, unusual);
    QCOMPARE(dark.colour(QStringLiteral("search"), QStringLiteral("found")), unusual);
    dark.setColour(QStringLiteral("search"), QStringLiteral("found"), Qt::red);
    QCOMPARE(dark.colour(QStringLiteral("search"), QStringLiteral("found")), QColor(Qt::red));
    QCOMPARE(dark.colour(ColourRole::FocusRing), unusual);
}

QTEST_GUILESS_MAIN(TestColourTable)
#include "test_colour_table.moc"
