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
#include "chrono/look/library_look.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"
#include "chrono/look/window_place.h"
#include "chrono/preview_panel/c_preview_panel.h"
#include "chrono/sections_window/c_settings_section.h"
#include "chrono/sections_window/c_preferences_window.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QMap>
#include <QScopeGuard>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QSplitterHandle>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTest>
#include <QToolButton>
#include <QTreeWidget>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// test_preview_panel.cpp 7.1.100

// --- Version history ----------------------------------------------------
// v7.1.100: The panel's width when its window opens straight on its page
// v7.0.85: The window is called Preferences (D-079)
// v6.0.82: The window Settings is a CPreferencesWindow (D-075)
// v4.0.68: A Settings window closed on the page of the panel (D-061)
// v4.0.67: keepWindowWidth() (D-059)
// v3.1.35: The panel in the preview background
// v3.1.15: As Chrono IP Scanner: the handle bar right of the list, dragged shut narrows, opens inside its size at start, a
//          scrolling page, a page of Settings, one switch for two tabs
// v3.1.14: Initial release

using chrono::ColourRole;
using chrono::ColourTable;
using chrono::scaledSize;

namespace {

const QColor arrowProbe(0xff, 0x00, 0xc8);
constexpr int firstWidth = 400;

// A list and its preview panel in a section with 12 pixels round it, the right one free for the handle bar.
CPreviewPanel* addSection(QWidget* parent, QLayout* into, QSettings& settings, bool openAtFirst,
                          QAbstractButton* button = nullptr, const QString& key = QStringLiteral("preview"))
{
    auto* section = new QWidget(parent);
    auto* row = new QHBoxLayout(section);
    row->setContentsMargins(scaledSize(12), scaledSize(12), scaledSize(12), scaledSize(12));
    auto* panel = new CPreviewPanel(section, new QTreeWidget, new QLabel(QStringLiteral("Details of the device")),
                                    button, settings, key, openAtFirst);
    row->addWidget(panel->splitter());
    if (into != nullptr)
        into->addWidget(section);
    return panel;
}

void showAt(QWidget& window)
{
    ColourTable colours = ColourTable::dark();
    colours.setColour(ColourRole::PreviewTabArrow, arrowProbe);
    chrono::giveOwnColours(&window, colours);
    window.resize(firstWidth, 300);
    window.move(0, 0);
    window.show();
}

// A window with a list and its preview panel.
struct Window {
    explicit Window(QSettings& settings, bool openAtFirst = false)
    {
        auto* column = new QVBoxLayout(&window);
        column->setContentsMargins(0, 0, 0, 0);
        preview = addSection(&window, column, settings, openAtFirst);
        list = preview->splitter()->widget(0);
        panel = preview->splitter()->widget(1);
        showAt(window);
    }

    // The handle bar's place in the window's own coordinates: right of the list, or of the open panel.
    QRect rightOfTheSplitter() const
    {
        const QSplitter* split = preview->splitter();
        const QRect place(split->mapTo(&window, QPoint(0, 0)), split->size());
        return {place.right() + 1, place.top(), scaledSize(12), place.height()};
    }

    QWidget window;
    QWidget* list = nullptr;
    QWidget* panel = nullptr;
    CPreviewPanel* preview = nullptr;
};

// A page of the library's Preferences window, without settings.
class Page : public CSettingsSection
{
public:
    explicit Page(const QString& title)
        : m_title(title)
    {
    }
    QString title() const override { return m_title; }
    void restoreDefaults() override {}
    bool hasChanges() const override { return false; }
    void save() override {}
    void revert() override {}

private:
    QString m_title;
};

// The handle of the splitter dragged by `by` pixels and let go.
void drag(CPreviewPanel* preview, int by)
{
    QSplitterHandle* handle = preview->splitter()->handle(1);
    const QPoint start = handle->rect().center();
    QTest::mousePress(handle, Qt::LeftButton, {}, start);
    QTest::mouseMove(handle, start + QPoint(by, 0));
    QTest::mouseRelease(handle, Qt::LeftButton, {}, start + QPoint(by, 0));
}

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
    void theHandleBarStandsRightOfTheList();
    void theArrowPointsRightClosedAndLeftOpen();
    void aClickOpensOutwardAndClosesAgain();
    void draggedShutThePanelClosesAndTheWindowNarrows();
    void anOpenPanelOpensInsideTheWindowAtStart();
    void aKeptSizeHoldsTheOpenPanel();
    void theFirstSizeHoldsTheOpenPanel();
    void theWidthIsKeptInLines();
    void inAScrollingPageTheHandleBarFollowsTheScrollBar();
    void aPageWithThePanelOpenWidensTheWindowAndLeavingNarrowsIt();
    void twoTabsShareOneSwitchAndOneWidening();
    void thePanelIsInThePreviewBackground();
    void aPanelThatKeepsTheWindowTakesItsRoomFromTheList();
    void aSettingsWindowClosedOnThePanelsPageDoesNotGrow_data();
    void aSettingsWindowClosedOnThePanelsPageDoesNotGrow();
    void theFirstOpeningHasTheKeptWidth_data();
    void theFirstOpeningHasTheKeptWidth();

private:
    QTemporaryDir m_folder;
    int m_files = 0;
    QString settingsFile() { return m_folder.filePath(QStringLiteral("settings-%1.ini").arg(++m_files)); }
};

void TestPreviewPanel::theHandleBarStandsRightOfTheList()
{
    QSettings settings(settingsFile(), QSettings::IniFormat);
    Window host(settings);
    QVERIFY(QTest::qWaitForWindowExposed(&host.window));
    CPreviewHandleBar* bar = host.preview->handleBar();
    QVERIFY(bar->isVisible());
    QCOMPARE(bar->parentWidget(), &host.window);
    // Directly right of the list, in the margin the layout leaves, as tall as the list.
    QCOMPARE(bar->geometry(), host.rightOfTheSplitter());
    // The tab: 10 pixels wide with 1 free on each side, two lines tall, in the middle of the list's height.
    const QRect tab = bar->tab();
    QCOMPARE(tab.width(), scaledSize(10));
    QCOMPARE(tab.left(), scaledSize(1));
    QCOMPARE(tab.height(), bar->fontMetrics().height() * 2);
    QVERIFY(qAbs(tab.center().y() - bar->height() / 2) <= 1);
    QCOMPARE(bar->toolTip(), QStringLiteral("Details"));
    // Open, it stands right of the panel.
    host.preview->setOpen(true);
    QTRY_COMPARE(bar->geometry(), host.rightOfTheSplitter());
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
    QTRY_VERIFY(bar->isPanelOpen());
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
    QCOMPARE(host.window.width() - windowWidth, host.panel->width() + host.preview->splitter()->handleWidth());
    QCOMPARE(CPreviewPanel::extraWidth(&host.window), host.window.width() - windowWidth);
    QTRY_COMPARE(bar->geometry(), host.rightOfTheSplitter());
    // A click beside the tab does nothing.
    QTest::mouseClick(bar, Qt::LeftButton, {}, QPoint(bar->tab().center().x(), 2));
    QVERIFY(host.preview->isOpen());
    QTest::mouseClick(bar, Qt::LeftButton, {}, bar->tab().center());
    QVERIFY(!host.preview->isOpen());
    QVERIFY(!host.panel->isVisible());
    QTRY_COMPARE(host.window.width(), windowWidth);
    QCOMPARE(CPreviewPanel::extraWidth(&host.window), 0);
}

void TestPreviewPanel::draggedShutThePanelClosesAndTheWindowNarrows()
{
    QSettings settings(settingsFile(), QSettings::IniFormat);
    Window host(settings, true);
    QVERIFY(QTest::qWaitForWindowExposed(&host.window));
    QVERIFY(host.preview->isOpen());
    QTRY_VERIFY(host.panel->width() > 0);
    const int opened = host.window.width();
    // As in Chrono IP Scanner: while dragged, the window keeps its width and the list takes the room the panel gives
    // up; let go shut, the window gives back the room the panel still had: its handle.
    drag(host.preview, host.window.width());
    QVERIFY(!host.preview->isOpen());
    QCOMPARE(settings.value(QStringLiteral("preview-open")).toBool(), false);
    QTRY_VERIFY(!host.panel->isVisible());
    QTRY_COMPARE(host.window.width(), opened - host.preview->splitter()->handleWidth());
    QCOMPARE(CPreviewPanel::extraWidth(&host.window), 0);
    QVERIFY(!host.preview->handleBar()->isPanelOpen());
    QTRY_COMPARE(host.preview->handleBar()->geometry(), host.rightOfTheSplitter());
    // Opened again, it opens outward from there.
    host.preview->setOpen(true);
    QTRY_VERIFY(host.window.width() > opened - host.preview->splitter()->handleWidth());
}

void TestPreviewPanel::anOpenPanelOpensInsideTheWindowAtStart()
{
    QSettings closedSettings(settingsFile(), QSettings::IniFormat);
    Window closed(closedSettings);
    QVERIFY(QTest::qWaitForWindowExposed(&closed.window));
    QSettings settings(settingsFile(), QSettings::IniFormat);
    Window host(settings, true);
    QVERIFY(QTest::qWaitForWindowExposed(&host.window));
    // The window's size holds the open panel: it stays as wide, the panel takes its room from the list.
    QTRY_VERIFY(host.panel->isVisible() && host.panel->width() > 0);
    QCOMPARE(host.window.width(), firstWidth);
    const int room = host.panel->width() + host.preview->splitter()->handleWidth();
    QCOMPARE(CPreviewPanel::extraWidth(&host.window), room);
    // Closed, the window is narrower by that room, and the list as wide as in a window that started closed.
    host.preview->setOpen(false);
    QTRY_COMPARE(host.window.width(), firstWidth - room);
    QTRY_COMPARE(host.list->width(), closed.list->width() - room);
}

void TestPreviewPanel::aKeptSizeHoldsTheOpenPanel()
{
    // A size kept with the panel open (as 3.1.14 kept it) opens as it was, never wider by the panel again.
    QSettings settings(settingsFile(), QSettings::IniFormat);
    settings.setValue(QStringLiteral("window-size"), QSizeF(700, 300));
    settings.setValue(QStringLiteral("preview-open"), true);
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    column->setContentsMargins(0, 0, 0, 0);
    CPreviewPanel* preview = addSection(&window, column, settings, false);
    new chrono::WindowPlace(&window, settings, QStringLiteral("window"));
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QTRY_VERIFY(preview->splitter()->widget(1)->width() > 0);
    QCOMPARE(window.width(), 700);
    // Closed and kept: the size kept is the window as it is.
    preview->setOpen(false);
    QTRY_VERIFY(window.width() < 700);
    window.close();
    QCOMPARE(settings.value(QStringLiteral("window-size")).toSizeF().width(), double(window.width()));
}

void TestPreviewPanel::theFirstSizeHoldsTheOpenPanel()
{
    // The first size is the window with the panel open, never that plus the panel.
    QSettings settings(settingsFile(), QSettings::IniFormat);
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    column->setContentsMargins(0, 0, 0, 0);
    CPreviewPanel* preview = addSection(&window, column, settings, true);
    new chrono::WindowPlace(&window, settings, QStringLiteral("window"), QSize(640, 300));
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QTRY_VERIFY(preview->splitter()->widget(1)->width() > 0);
    QCOMPARE(window.frameGeometry().width(), 640);
}

void TestPreviewPanel::theWidthIsKeptInLines()
{
    const QString file = settingsFile();
    int width = 0;
    {
        QSettings settings(file, QSettings::IniFormat);
        Window host(settings, true);
        QVERIFY(QTest::qWaitForWindowExposed(&host.window));
        QTRY_VERIFY(host.panel->width() > 0);
        drag(host.preview, -10);
        QTRY_VERIFY(host.panel->width() > 0);
        width = host.panel->width();
        const double lines = settings.value(QStringLiteral("preview-width")).toDouble();
        QVERIFY2(qAbs(lines - double(width) / host.list->fontMetrics().height()) < 0.01, qPrintable(QString::number(lines)));
        host.preview->setOpen(false);
    }
    QSettings settings(file, QSettings::IniFormat);
    Window host(settings);
    QVERIFY(QTest::qWaitForWindowExposed(&host.window));
    QVERIFY(!host.preview->isOpen());
    host.preview->setOpen(true);
    QTRY_COMPARE(host.panel->width(), width);
}

void TestPreviewPanel::inAScrollingPageTheHandleBarFollowsTheScrollBar()
{
    QSettings settings(settingsFile(), QSettings::IniFormat);
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    column->setContentsMargins(scaledSize(12), scaledSize(12), scaledSize(12), scaledSize(12));
    auto* area = new QScrollArea(&window);
    area->setWidgetResizable(true);
    auto* page = new QWidget;
    auto* rows = new QVBoxLayout(page);
    CPreviewPanel* preview = addSection(page, rows, settings, false);
    preview->splitter()->setMinimumHeight(600);
    area->setWidget(page);
    column->addWidget(area);
    showAt(window);
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    CPreviewHandleBar* bar = preview->handleBar();
    // At the scroll area's right edge, cut to the part of the list in view.
    const QRect view(area->viewport()->mapTo(&window, QPoint(0, 0)), area->viewport()->size());
    QTRY_COMPARE(bar->x(), area->mapTo(&window, QPoint(area->width(), 0)).x());
    QVERIFY(bar->geometry().top() >= view.top());
    QVERIFY(bar->geometry().bottom() <= view.bottom());
    const int listTop = preview->splitter()->mapTo(&window, QPoint(0, 0)).y();
    area->verticalScrollBar()->setValue(area->verticalScrollBar()->maximum());
    // Scrolled down, the list's top is out of view: the bar starts at the top of the view.
    QVERIFY(preview->splitter()->mapTo(&window, QPoint(0, 0)).y() < listTop);
    QCOMPARE(bar->geometry().top(), view.top());
    QVERIFY(bar->geometry().bottom() <= view.bottom());
}

void TestPreviewPanel::aPageWithThePanelOpenWidensTheWindowAndLeavingNarrowsIt()
{
    QSettings settings(settingsFile(), QSettings::IniFormat);
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    column->setContentsMargins(0, 0, 0, 0);
    auto* pages = new QStackedWidget(&window);
    auto* other = new QLabel(QStringLiteral("Another page"));
    pages->addWidget(other);
    auto* holder = new QWidget;
    auto* rows = new QVBoxLayout(holder);
    rows->setContentsMargins(0, 0, 0, 0);
    CPreviewPanel* preview = addSection(holder, rows, settings, true);
    preview->followSection();
    pages->addWidget(holder);
    column->addWidget(pages);
    showAt(window);
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QCOMPARE(window.width(), firstWidth);
    // Arriving on the page: wider by the panel.
    pages->setCurrentWidget(holder);
    QTRY_VERIFY(window.width() > firstWidth);
    QTRY_COMPARE(window.width(), firstWidth + CPreviewPanel::extraWidth(&window));
    // Leaving it: narrower again; the panel stays open for the next time.
    pages->setCurrentWidget(other);
    QTRY_COMPARE(window.width(), firstWidth);
    QVERIFY(preview->isOpen());
    pages->setCurrentWidget(holder);
    QTRY_VERIFY(window.width() > firstWidth);
}

void TestPreviewPanel::twoTabsShareOneSwitchAndOneWidening()
{
    QSettings settings(settingsFile(), QSettings::IniFormat);
    QWidget window;
    auto* column = new QVBoxLayout(&window);
    column->setContentsMargins(0, 0, 0, 0);
    auto* tabs = new QTabWidget(&window);
    auto* button = new QToolButton;
    tabs->setCornerWidget(button);
    QList<CPreviewPanel*> panels;
    for (const QString& name : {QStringLiteral("One"), QStringLiteral("Two")}) {
        auto* page = new QWidget;
        auto* rows = new QVBoxLayout(page);
        rows->setContentsMargins(0, 0, 0, 0);
        panels.append(addSection(page, rows, settings, false, button));
        tabs->addTab(page, name);
    }
    QObject::connect(tabs, &QTabWidget::currentChanged, tabs, [&panels](int tab) { panels.at(tab)->showKeptWidth(); });
    column->addWidget(tabs);
    showAt(window);
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    // The switch opens both; the handle bar of either tab closes both.
    button->click();
    QVERIFY(panels.at(0)->isOpen() && panels.at(1)->isOpen());
    QTRY_VERIFY(window.width() > firstWidth);
    const int widened = window.width();
    tabs->setCurrentIndex(1);
    QTRY_VERIFY(panels.at(1)->splitter()->widget(1)->isVisible());
    // Switching tabs never makes the window jump.
    QCOMPARE(window.width(), widened);
    QTRY_VERIFY(panels.at(1)->handleBar()->isVisible());
    QVERIFY(!panels.at(0)->handleBar()->isVisible());
    CPreviewHandleBar* bar = panels.at(1)->handleBar();
    QTest::mouseClick(bar, Qt::LeftButton, {}, bar->tab().center());
    QVERIFY(!button->isChecked());
    QVERIFY(!panels.at(0)->isOpen());
    QTRY_COMPARE(window.width(), firstWidth);
}

void TestPreviewPanel::thePanelIsInThePreviewBackground()
{
    QSettings settings(m_folder.filePath(QStringLiteral("background.ini")), QSettings::IniFormat);
    Window shown(settings, true);
    QVERIFY(QTest::qWaitForWindowExposed(&shown.window));
    QVERIFY(shown.panel->isVisible());
    const QImage image = shown.panel->grab().toImage();
    QCOMPARE(image.pixelColor(QPoint(2, shown.panel->height() - 3) * image.devicePixelRatio()),
             chrono::coloursOf(shown.panel).colour(ColourRole::PreviewBackground));
}

void TestPreviewPanel::aPanelThatKeepsTheWindowTakesItsRoomFromTheList()
{
    QSettings settings(m_folder.filePath(QStringLiteral("keeps.ini")), QSettings::IniFormat);
    Window shown(settings);
    shown.preview->keepWindowWidth();
    QVERIFY(QTest::qWaitForWindowExposed(&shown.window));
    // At the right edge of the screen, where a panel that widens its window moves it.
    const QRect room = shown.window.screen()->availableGeometry();
    shown.window.move(room.right() + 1 - firstWidth, 0);
    const QRect place = shown.window.geometry();
    const int list = shown.list->width();
    const QString widthKey = QStringLiteral("preview-width");
    settings.setValue(widthKey, 100.0);  // more than there is room for
    for (int i = 0; i < 2; ++i) {
        shown.preview->setOpen(true);
        QTest::qWait(30);
        QVERIFY(shown.panel->isVisible() && shown.panel->width() > 0);
        QCOMPARE(shown.window.geometry(), place);
        QCOMPARE(CPreviewPanel::extraWidth(&shown.window), 0);
        QCOMPARE(shown.list->width() + shown.panel->width() + shown.preview->splitter()->handleWidth(), list);
        // Opening it in a narrow window keeps the width asked for.
        QCOMPARE(settings.value(widthKey).toDouble(), 100.0);
        shown.preview->setOpen(false);
        QTest::qWait(30);
        QCOMPARE(shown.window.geometry(), place);
        QCOMPARE(shown.list->width(), list);
    }
    // Dragged narrower: that width is kept; dragged shut: closed. The window stays.
    shown.preview->setOpen(true);
    QTest::qWait(30);
    const int before = shown.panel->width();
    drag(shown.preview, 5);
    QVERIFY(shown.panel->width() <= before);
    QVERIFY(settings.value(widthKey).toDouble() < 100.0);
    drag(shown.preview, firstWidth);
    QTRY_VERIFY(!shown.panel->isVisible());
    QVERIFY(!shown.preview->isOpen());
    QCOMPARE(shown.window.geometry(), place);
    QTRY_COMPARE(shown.list->width(), list);
}

void TestPreviewPanel::aSettingsWindowClosedOnThePanelsPageDoesNotGrow_data()
{
    QTest::addColumn<bool>("opensOnThePanelsPage");
    QTest::newRow("opens on another page") << false;
    QTest::newRow("opens on the page of the panel") << true;
}

void TestPreviewPanel::aSettingsWindowClosedOnThePanelsPageDoesNotGrow()
{
    // The library's own Preferences window, which keeps its size and place: opened, closed on the page of the open panel, and made again.
    QFETCH(bool, opensOnThePanelsPage);
    chrono::useLibraryLook();
    QSettings settings(settingsFile(), QSettings::IniFormat);
    QList<int> opened, withPanel;
    int withoutPanel = 0;
    for (int time = 0; time < 4; ++time) {
        CPreferencesWindow window(QStringLiteral("Chrono Test"), &settings, QSize(900, 500), QSize(200, 150));
        auto* page = new Page(QStringLiteral("Services"));
        CPreviewPanel* preview = addSection(page, page->addGroup(QStringLiteral("Services")), settings, true);
        preview->followSection();
        auto* other = new Page(QStringLiteral("General"));
        other->addGroup(QStringLiteral("General"))->addWidget(new QLabel(QStringLiteral("Another page")));
        const int panelsPage = window.addSection(page);
        const int otherPage = window.addSection(other);
        window.setCurrentSection(opensOnThePanelsPage ? panelsPage : otherPage);
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        QTest::qWait(30);
        opened.append(window.width());
        window.setCurrentSection(panelsPage);
        QTRY_VERIFY(preview->splitter()->widget(1)->isVisible());
        QTest::qWait(30);
        withPanel.append(window.width());
        // On another page and back; the size without the panel is the first size, less the frame.
        window.setCurrentSection(otherPage);
        QTRY_COMPARE(window.width(), 900 - chrono::frameAround(&window).width());
        withoutPanel = window.width();
        window.setCurrentSection(panelsPage);
        QTRY_COMPARE(window.width(), withPanel.last());
        // The last time closed while it fills the screen: the size it goes back to is kept, without the panel's room too.
        if (time == 3) {
            window.showMaximized();
            QTRY_VERIFY(window.width() > 1800);
            QTest::qWait(30);
        }
        window.close();
        for (const QString& key : settings.allKeys()) {
            if (key.endsWith(QStringLiteral("-size")))
                QCOMPARE(settings.value(key).toSizeF().width(), double(withoutPanel));
        }
    }
    // Each time as wide as the time before, and the same on whichever page it opens: the room of the panel comes on its page.
    QCOMPARE(opened, QList<int>(4, opened.first()));
    QCOMPARE(withPanel, QList<int>(4, withPanel.first()));
    QVERIFY(withPanel.first() > 900);
    QCOMPARE(opened.first(), opensOnThePanelsPage ? withPanel.first() : withoutPanel);
}

void TestPreviewPanel::theFirstOpeningHasTheKeptWidth_data()
{
    QTest::addColumn<int>("scale");
    QTest::addColumn<bool>("scrolls");
    for (const int scale : {100, 150}) {
        for (const bool scrolls : {false, true})
            QTest::addRow("%d%%, %s", scale, scrolls ? "with a scroll bar" : "without a scroll bar") << scale << scrolls;
    }
}

void TestPreviewPanel::theFirstOpeningHasTheKeptWidth()
{
    // A Preferences window that opens straight on the page of the open panel: the panel as wide as it is kept, and as after another page.
    QFETCH(int, scale);
    QFETCH(bool, scrolls);
    chrono::useLibraryLook();
    const auto back = qScopeGuard([] { chrono::setProgramScale(100); });
    chrono::setProgramScale(scale);
    QSettings settings(settingsFile(), QSettings::IniFormat);
    const QString widthKey = QStringLiteral("preview-width");
    CPreferencesWindow window(QStringLiteral("Chrono Test"), &settings, QSize(900, 500), QSize(700, 400));
    const int kept = scaledSize(250);
    const double keptLines = double(kept) / window.fontMetrics().height();
    settings.setValue(widthKey, keptLines);
    auto* other = new Page(QStringLiteral("General"));
    other->addGroup(QStringLiteral("General"))->addWidget(new QLabel(QStringLiteral("Another page")));
    auto* page = new Page(QStringLiteral("Services"));
    CPreviewPanel* preview = addSection(page, page->addGroup(QStringLiteral("Services")), settings, true);
    preview->followSection();
    if (scrolls)
        preview->splitter()->setMinimumHeight(scaledSize(900));
    const int otherPage = window.addSection(other);
    const int panelsPage = window.addSection(page);
    window.setCurrentSection(panelsPage);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QTest::qWait(50);
    const auto* area = qobject_cast<QScrollArea*>(page->parentWidget()->parentWidget());
    QVERIFY(area != nullptr);
    QCOMPARE(area->verticalScrollBar()->isVisible(), scrolls);
    const QWidget* panel = preview->splitter()->widget(1);
    const int first = panel->width();
    const int firstWindow = window.width();
    const double firstLines = settings.value(widthKey).toDouble();
    window.setCurrentSection(otherPage);
    QTRY_VERIFY(!panel->isVisible());
    QTest::qWait(50);
    window.setCurrentSection(panelsPage);
    QTRY_VERIFY(panel->isVisible());
    QTest::qWait(50);
    QCOMPARE(first, kept);
    QCOMPARE(panel->width(), kept);
    QCOMPARE(firstWindow, window.width());
    QCOMPARE(firstLines, keptLines);
    QCOMPARE(settings.value(widthKey).toDouble(), keptLines);
}

QTEST_MAIN(TestPreviewPanel)
#include "test_preview_panel.moc"
