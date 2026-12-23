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
#include "chrono/sections_window/c_settings_section.h"
#include "chrono/sections_window/c_preferences_window.h"

#include <QApplication>
#include <QLabel>
#include <QImage>
#include <QListWidget>
#include <QPainter>
#include <QScrollBar>
#include <QSettings>
#include <QStyleFactory>
#include <QTemporaryDir>
#include <QVBoxLayout>
#include <QtTest>

#include <algorithm>
#include <cmath>
#include <memory>

// --- Version ------------------------------------------------------------
// test_row_heights.cpp 6.0.82

// --- Version history ----------------------------------------------------
// v6.0.82: The window Settings is a CPreferencesWindow (D-075)
// v2.2.11: The rows divide the list's room in the proportion of its room at 100%, also with the window dragged taller
// v2.2.10: Initial release: the rows of the Settings list scale exactly with the window at all 31 scales

namespace {

class PlainSection : public CSettingsSection
{
public:
    explicit PlainSection(const QString &name)
        : m_name(name)
    {
        addGroup(QStringLiteral("Group"))->addWidget(new QLabel(QStringLiteral("Text")));
    }
    QString title() const override { return m_name; }
    bool hasChanges() const override { return false; }
    void save() override {}
    void revert() override {}
    void restoreDefaults() override {}

private:
    QString m_name;
};

constexpr int rows = 18;

} // namespace

class TestRowHeights : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void theRowsDivideTheListsRoom();

private:
    // The height of all rows together, as the list lays them out.
    int rowsHeight() const;
    // The list's room at 100%, as the window states it.
    double roomAtFullSize() const;
    // At `percent`: the window states the room at 100% as its height at 100% less the rest of it at 100% (`rest`);
    // the rows divide the real room in that proportion, each ending at its exact place rounded down, with no scroll bar.
    void checkRows(int percent, double rest, int row);
    // Whether the words of every row are inside their row, as the style draws them; the first row that is not is told.
    bool wordsFit() const;

    QTemporaryDir m_folder;
    std::unique_ptr<QSettings> m_settings;
    std::unique_ptr<CSettingsWindow> m_window;
};

void TestRowHeights::initTestCase()
{
    chrono::useLibraryLook();
    QApplication::setStyle(new chrono::ScaledStyle(QStyleFactory::create("Fusion")));  // as the program does
    m_settings = std::make_unique<QSettings>(m_folder.filePath("settings.ini"), QSettings::IniFormat);
    // Small enough at 100% that it is not bounded by the screen at 200%.
    m_window = std::make_unique<CPreferencesWindow>("Program", m_settings.get(), QSize(700, 460), QSize(600, 0));
    for (int section = 0; section < rows; ++section)
        m_window->addSection(new PlainSection(QStringLiteral("Section with a long name %1").arg(section + 1)));
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
}

void TestRowHeights::cleanupTestCase()
{
    chrono::setProgramScale(100);
    m_window.reset();
}

int TestRowHeights::rowsHeight() const
{
    const QListWidget *list = m_window->sectionList();
    int height = 0;
    for (int row = 0; row < list->count(); ++row)
        height += list->visualItemRect(list->item(row)).height();
    return height;
}

bool TestRowHeights::wordsFit() const
{
    const QListWidget *list = m_window->sectionList();
    const QFontMetrics metrics(list->font());
    for (int row = 0; row < list->count(); ++row) {
        const QListWidgetItem *item = list->item(row);
        QStyleOptionViewItem option;
        option.initFrom(list->viewport());
        option.rect = list->visualItemRect(item);
        option.font = list->font();
        option.fontMetrics = metrics;
        option.text = item->text();
        option.features = QStyleOptionViewItem::HasDisplay;
        option.displayAlignment = Qt::AlignLeft | Qt::AlignVCenter;
        option.index = list->model()->index(row, 0);
        option.widget = list;
        option.state = QStyle::State_Enabled;
        option.palette.setColor(QPalette::Text, Qt::black);
        // Drawn by the style with room above and below, the same amount, so the words stand where they stand in the
        // row: a letter outside the row is a letter the row cuts off.
        constexpr int room = 20;
        const QRect real = option.rect;
        option.rect = QRect(0, room, real.width(), real.height()).adjusted(0, -room, 0, room);
        QImage drawn(option.rect.size(), QImage::Format_ARGB32);
        drawn.fill(Qt::white);
        {
            QPainter painter(&drawn);
            list->style()->drawControl(QStyle::CE_ItemViewItem, &option, &painter, list);
        }
        int highest = drawn.height();
        int lowest = -1;
        for (int y = 0; y < drawn.height(); ++y) {
            for (int x = 0; x < drawn.width(); ++x) {
                if (qGray(drawn.pixel(x, y)) < 160) {
                    highest = std::min(highest, y);
                    lowest = std::max(lowest, y);
                }
            }
        }
        if (highest < room || lowest >= room + real.height()) {
            qInfo("row %d: letters from %d to %d, row from %d to %d", row, highest - room, lowest - room, 0, real.height() - 1);
            return false;
        }
    }
    return true;
}

double TestRowHeights::roomAtFullSize() const
{
    return m_window->sectionList()->property(chrono::listRoomAtFullSizeProperty).toDouble();
}

void TestRowHeights::checkRows(int percent, double rest, int row)
{
    const QListWidget *list = m_window->sectionList();
    const double factor = percent / 100.0;
    const QString where = QStringLiteral("%1%, window %2 high").arg(percent).arg(m_window->height());
    QTRY_VERIFY2(std::abs(roomAtFullSize() - (m_window->height() / factor - rest)) < 0.001,
                 qPrintable(where + QStringLiteral(": room at 100%% %1, expected %2").arg(roomAtFullSize()).arg(m_window->height() / factor - rest)));
    const int room = list->viewport()->height();
    const auto exact = static_cast<int>(std::floor(rows * row * room / roomAtFullSize() + 1e-9));
    QTRY_COMPARE(rowsHeight(), exact);
    QVERIFY2(rowsHeight() <= room, qPrintable(where));
    QVERIFY2(!list->verticalScrollBar()->isVisible(), qPrintable(where));
}

void TestRowHeights::theRowsDivideTheListsRoom()
{
    chrono::setProgramScale(100);
    QTRY_COMPARE(m_window->sectionList()->count(), rows);
    const QSize window = m_window->size();
    const int all = rowsHeight();
    QCOMPARE(all % rows, 0);  // every row as high as the next at 100%
    const int row = all / rows;
    QVERIFY(!m_window->sectionList()->verticalScrollBar()->isVisible());
    // At 100% the room the window states is the room the list has.
    QTRY_COMPARE(roomAtFullSize(), double(m_window->sectionList()->viewport()->height()));
    const double rest = window.height() - roomAtFullSize();
    constexpr int taller = 40;  // at 100%
    QStringList cut;
    for (int percent = 50; percent <= 200; percent += 5) {
        chrono::setProgramScale(percent);
        QTRY_VERIFY2(std::abs(m_window->height() - window.height() * percent / 100) <= 1, qPrintable(QStringLiteral("%1%: window %2 x %3, at 100%% %4 x %5, smallest %6, screen %7").arg(percent).arg(m_window->width()).arg(m_window->height()).arg(window.width()).arg(window.height()).arg(m_window->minimumSizeHint().height()).arg(m_window->screen()->availableGeometry().height())));
        QCoreApplication::processEvents();
        checkRows(percent, rest, row);
        if (!wordsFit())
            cut << QString::number(percent);
        // Dragged taller: both rooms grow alike.
        const QSize given = m_window->size();
        m_window->resize(given.width(), given.height() + chrono::scaledSize(taller));
        QTRY_COMPARE(m_window->height(), given.height() + chrono::scaledSize(taller));
        QCoreApplication::processEvents();
        checkRows(percent, rest, row);
        m_window->resize(given);
        QTRY_COMPARE(m_window->size(), given);
    }
    // The owner looks at these himself: they are told, not checked (Q129, 18 December 2026).
    if (!cut.isEmpty())
        qInfo("Letters reach outside their row at %s%%", qPrintable(cut.join(QStringLiteral("%, "))));
}

QTEST_MAIN(TestRowHeights)
#include "test_row_heights.moc"
