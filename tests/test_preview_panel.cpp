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
#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"
#include "chrono/preview_panel/c_preview_panel.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QMap>
#include <QSettings>
#include <QSplitterHandle>
#include <QTemporaryDir>
#include <QTest>
#include <QTreeWidget>

// --- Version ------------------------------------------------------------
// test_preview_panel.cpp 3.1.14

// --- Version history ----------------------------------------------------
// v3.1.14: Initial release

using chrono::ColourRole;
using chrono::ColourTable;
using chrono::scaledSize;

namespace {

const QColor arrowProbe(0xff, 0x00, 0xc8);

// A window with a list and its preview panel, its right margin of 12 pixels free for the handle bar.
struct Window {
    explicit Window(QSettings& settings, bool openAtFirst = false)
    {
        auto* row = new QHBoxLayout(&window);
        row->setContentsMargins(scaledSize(12), scaledSize(12), scaledSize(12), scaledSize(12));
        list = new QTreeWidget;
        panel = new QLabel(QStringLiteral("Details of the device"));
        preview = new CPreviewPanel(list, panel, settings, QStringLiteral("preview"), openAtFirst, &window);
        row->addWidget(preview->widget());
        ColourTable colours = ColourTable::dark();
        colours.setColour(ColourRole::PreviewTabArrow, arrowProbe);
        chrono::giveOwnColours(&window, colours);
        window.resize(400, 300);
        window.move(0, 0);
        window.show();
    }

    QWidget window;
    QTreeWidget* list = nullptr;
    QLabel* panel = nullptr;
    CPreviewPanel* preview = nullptr;
};

// The arrow's pixels in its leftmost and in its rightmost column: the base of the triangle is the tall side, the tip
// the short one.
std::pair<int, int> arrowLeftAndRight(CPreviewHandleBar* bar)
{
    const QImage image = bar->grab().toImage();
    const QRect tab = bar->tab();
    QMap<int, int> columns;
    for (int y = tab.top(); y <= tab.bottom(); ++y) {
        for (int x = tab.left(); x <= tab.right(); ++x) {
            const QColor pixel = image.pixelColor(x, y);
            // Antialiased edges count when they lean to the arrow's colour.
            if (pixel.red() > 200 && pixel.blue() > 120 && pixel.green() < 100)
                columns[x] += 1;
        }
    }
    if (columns.isEmpty())
        return {0, 0};
    return {columns.first(), columns.last()};
}

} // namespace

class TestPreviewPanel : public QObject
{
    Q_OBJECT

private slots:
    void theHandleBarStandsInTheRightMargin();
    void theArrowPointsRightClosedAndLeftOpen();
    void aClickOpensOutwardAndClosesAgain();
    void draggedShutThePanelCloses();
    void theWidthIsKeptInLines();

private:
    QTemporaryDir m_folder;
    int m_files = 0;
    QString settingsFile() { return m_folder.filePath(QStringLiteral("settings-%1.ini").arg(++m_files)); }
};

void TestPreviewPanel::theHandleBarStandsInTheRightMargin()
{
    QSettings settings(settingsFile(), QSettings::IniFormat);
    Window host(settings);
    QVERIFY(QTest::qWaitForWindowExposed(&host.window));
    CPreviewHandleBar* bar = host.preview->handleBar();
    QWidget* split = host.preview->widget();
    QVERIFY(bar->isVisible());
    QCOMPARE(bar->parentWidget(), &host.window);
    // In the 12 pixels at the window's right edge, as tall as the list.
    QCOMPARE(bar->geometry(), QRect(host.window.width() - scaledSize(12), split->y(), scaledSize(12), split->height()));
    // The tab: 10 pixels wide with 1 free on each side, two lines tall, in the middle of the list's height.
    const QRect tab = bar->tab();
    QCOMPARE(tab.width(), scaledSize(10));
    QCOMPARE(tab.left(), scaledSize(1));
    QCOMPARE(tab.height(), bar->fontMetrics().height() * 2);
    QVERIFY(qAbs(tab.center().y() - bar->height() / 2) <= 1);
    QCOMPARE(bar->toolTip(), QStringLiteral("Details"));
}

void TestPreviewPanel::theArrowPointsRightClosedAndLeftOpen()
{
    QSettings settings(settingsFile(), QSettings::IniFormat);
    Window host(settings);
    QVERIFY(QTest::qWaitForWindowExposed(&host.window));
    CPreviewHandleBar* bar = host.preview->handleBar();
    QVERIFY(!host.preview->isOpen());
    const auto [closedLeft, closedRight] = arrowLeftAndRight(bar);
    QVERIFY2(closedLeft > closedRight, "closed: the arrow points right, its base at the left");
    host.preview->setOpen(true);
    QVERIFY(bar->isPanelOpen());
    const auto [openLeft, openRight] = arrowLeftAndRight(bar);
    QVERIFY2(openRight > openLeft, "open: the arrow points left, its base at the right");
}

void TestPreviewPanel::aClickOpensOutwardAndClosesAgain()
{
    QSettings settings(settingsFile(), QSettings::IniFormat);
    Window host(settings);
    QVERIFY(QTest::qWaitForWindowExposed(&host.window));
    CPreviewHandleBar* bar = host.preview->handleBar();
    const int listWidth = host.list->width();
    const int windowWidth = host.window.width();
    QTest::mouseClick(bar, Qt::LeftButton, {}, bar->tab().center());
    QVERIFY(host.preview->isOpen());
    QVERIFY(host.panel->isVisible());
    // Outward: the window is wider, the list keeps its width.
    QTRY_VERIFY(host.window.width() > windowWidth);
    QTRY_COMPARE(host.list->width(), listWidth);
    QCOMPARE(host.window.width() - windowWidth, host.panel->width() + static_cast<QSplitter*>(host.preview->widget())->handleWidth());
    QCOMPARE(bar->x(), host.window.width() - scaledSize(12));
    // A click beside the tab does nothing.
    QTest::mouseClick(bar, Qt::LeftButton, {}, QPoint(bar->tab().center().x(), 2));
    QVERIFY(host.preview->isOpen());
    QTest::mouseClick(bar, Qt::LeftButton, {}, bar->tab().center());
    QVERIFY(!host.preview->isOpen());
    QVERIFY(!host.panel->isVisible());
    QTRY_COMPARE(host.window.width(), windowWidth);
}

void TestPreviewPanel::draggedShutThePanelCloses()
{
    QSettings settings(settingsFile(), QSettings::IniFormat);
    Window host(settings, true);
    QVERIFY(QTest::qWaitForWindowExposed(&host.window));
    QVERIFY(host.preview->isOpen());
    auto* split = static_cast<QSplitter*>(host.preview->widget());
    QSplitterHandle* handle = split->handle(1);
    const QPoint start = handle->rect().center();
    QTest::mousePress(handle, Qt::LeftButton, {}, start);
    QTest::mouseMove(handle, start + QPoint(host.window.width(), 0));
    QTest::mouseRelease(handle, Qt::LeftButton, {}, start + QPoint(host.window.width(), 0));
    QVERIFY(!host.preview->isOpen());
    QVERIFY(!host.preview->handleBar()->isPanelOpen());
    QCOMPARE(settings.value(QStringLiteral("preview-open")).toBool(), false);
}

void TestPreviewPanel::theWidthIsKeptInLines()
{
    const QString file = settingsFile();
    int width = 0;
    {
        QSettings settings(file, QSettings::IniFormat);
        Window host(settings, true);
        QVERIFY(QTest::qWaitForWindowExposed(&host.window));
        auto* split = static_cast<QSplitter*>(host.preview->widget());
        const int room = split->width() - split->handleWidth();
        width = host.list->fontMetrics().height() * 10;
        split->setSizes({room - width, width});
        host.preview->setOpen(false);
        const double lines = settings.value(QStringLiteral("preview-width")).toDouble();
        QVERIFY2(qAbs(lines - 10.0) < 0.1, qPrintable(QString::number(lines)));
    }
    QSettings settings(file, QSettings::IniFormat);
    Window host(settings);
    QVERIFY(QTest::qWaitForWindowExposed(&host.window));
    QVERIFY(!host.preview->isOpen());
    host.preview->setOpen(true);
    QTRY_COMPARE(host.panel->width(), width);
}

QTEST_MAIN(TestPreviewPanel)
#include "test_preview_panel.moc"
