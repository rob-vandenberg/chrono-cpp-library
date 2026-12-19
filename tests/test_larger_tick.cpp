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

#include "chrono/look/library_look.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/scaled_style.h"
#include "chrono/sections_window/c_scale_slider.h"

#include <QApplication>
#include <QImage>
#include <QStyleFactory>
#include <QtTest>

#include <memory>
#include <set>

// --- Version ------------------------------------------------------------
// test_larger_tick.cpp 2.2.11

// --- Version history ----------------------------------------------------
// v2.2.11: Initial release: the larger tick mark stands where the mark of its value stands, at all 31 scales

namespace {

constexpr int least = -9;
constexpr int most = 9;

// The columns where a tick mark is drawn, on the row where every mark ends, above the handle.
std::set<int> markColumns(const QImage &drawn, int row)
{
    std::set<int> columns;
    for (int x = 0; x < drawn.width(); ++x) {
        if (qGray(drawn.pixel(x, row)) < 200)
            columns.insert(x);
    }
    return columns;
}

} // namespace

class TestLargerTick : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void theLargerMarkStandsWhereItsValuesMarkStands();
};

void TestLargerTick::initTestCase()
{
    chrono::useLibraryLook();
    QApplication::setStyle(new chrono::ScaledStyle(QStyleFactory::create("Fusion")));  // as the program does
}

void TestLargerTick::cleanupTestCase()
{
    chrono::setProgramScale(100);
}

void TestLargerTick::theLargerMarkStandsWhereItsValuesMarkStands()
{
    constexpr int width = 300;  // at 100%
    for (int percent = 50; percent <= 200; percent += 5) {
        chrono::setProgramScale(percent);
        for (const int larger : {0, least, 4}) {
            CScaleSlider plain(least, most, 1, [](int level) { return QString::number(level); });
            CScaleSlider marked(least, most, 1, [](int level) { return QString::number(level); });
            marked.slider()->setLargerTick(larger);
            for (CScaleSlider *each : {&plain, &marked}) {
                each->resize(chrono::scaledSize(width), each->sizeHint().height());
                each->show();
            }
            QVERIFY(QTest::qWaitForWindowExposed(&marked));
            const QImage without = plain.slider()->grab().toImage();
            const QImage with = marked.slider()->grab().toImage();
            QCOMPARE(with.size(), without.size());
            // Every mark ends on the row of the longest mark's last pixel (4 pixels at 100%).
            const std::set<int> marks = markColumns(without, chrono::scaledSize(4) - 1);
            QCOMPARE(static_cast<int>(marks.size()), most - least + 1);
            // Every pixel the larger mark adds is in a column of a mark, and that column is the mark of its value.
            std::set<int> added;
            for (int y = 0; y < with.height(); ++y) {
                for (int x = 0; x < with.width(); ++x) {
                    if (with.pixel(x, y) != without.pixel(x, y))
                        added.insert(x);
                }
            }
            const QString where = QStringLiteral("%1%, larger at %2").arg(percent).arg(larger);
            QVERIFY2(added.size() == 1, qPrintable(where + QStringLiteral(": %1 columns changed").arg(added.size())));
            const int position = static_cast<int>(std::distance(marks.begin(), marks.find(*added.begin())));
            QVERIFY2(marks.count(*added.begin()) == 1, qPrintable(where + QStringLiteral(": column %1 has no mark").arg(*added.begin())));
            QCOMPARE(position, larger - least);
        }
    }
}

QTEST_MAIN(TestLargerTick)
#include "test_larger_tick.moc"
