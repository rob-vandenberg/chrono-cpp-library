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
#include "chrono/sections_window/c_key_pairs.h"
#include "chrono/sections_window/c_search_field.h"
#include "chrono/sections_window/c_sections_window.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"

#include <QApplication>
#include <QLabel>
#include <QListWidget>
#include <QScopeGuard>
#include <QSettings>
#include <QTemporaryDir>
#include <QVBoxLayout>
#include <QtTest>

#include <memory>

// --- Version ------------------------------------------------------------
// test_sections_window.cpp 7.1.98

// --- Version history ----------------------------------------------------
// v7.1.98: The window is as wide as its widest page needs, so no page gets a horizontal scroll bar
// v7.0.95: The list of sections is at least 180 wide
// v7.0.93: The list is as wide as its longest name, with no margin after it
// v5.0.73: The divider
// v3.1.35: The sidebar in its own background
// v1.1.1: Initial release: the search and the keys of the sections window, in a window of its own

namespace {

QWidget *pageWith(const QString &words)
{
    auto *page = new QWidget;
    (new QVBoxLayout(page))->addWidget(new QLabel(words));
    return page;
}

} // namespace

class TestSectionsWindow : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();
    void cleanup();
    void aWindowHasNoSearchUnlessItAsksForIt();
    void typingLeavesTheSectionsThatMatchAndEmptyingBringsThemBack();
    void aSubSectionKeepsItsSection();
    void nothingFoundSaysSo();
    void escEmptiesTheField();
    void theSearchKeyGoesToTheField();
    void aPairOfKeysRunsItsCommand();
    void theSidebarIsInItsOwnBackground();
    void theListIsAsWideAsItsLongestName();
    void theWindowIsAsWideAsItsWidestPageNeeds();
    void aDividerIsNoSection();
    void aDividerNeedsASectionAboveAndBelow();
    void aDividerFollowsTheScaling();

private:
    QStringList shownNames() const;

    QTemporaryDir m_folder;
    std::unique_ptr<QSettings> m_settings;
    std::unique_ptr<CSectionsWindow> m_window;
    int m_colours = -1;
};

void TestSectionsWindow::initTestCase()
{
    chrono::useLibraryLook();
    QVERIFY(m_folder.isValid());
}

void TestSectionsWindow::init()
{
    m_settings = std::make_unique<QSettings>(m_folder.filePath(QStringLiteral("window.ini")), QSettings::IniFormat);
    m_window = std::make_unique<CSectionsWindow>(m_settings.get(), QStringLiteral("sections"), QSize(600, 400), QSize(600, 400));
    m_window->addSection(QStringLiteral("General"), pageWith(QStringLiteral("Language of the program")));
    m_colours = m_window->addSection(QStringLiteral("Colours"), pageWith(QStringLiteral("Background of the text")));
    m_window->addSection(QStringLiteral("Margins"), pageWith(QStringLiteral("Width of the folding margin")), m_colours);
}

void TestSectionsWindow::cleanup()
{
    m_window.reset();
    m_settings.reset();
}

QStringList TestSectionsWindow::shownNames() const
{
    QStringList names;
    const QListWidget *list = m_window->sectionList();
    for (int row = 0; row < list->count(); ++row)
        if (!list->item(row)->isHidden())
            names.append(list->item(row)->text().trimmed());
    return names;
}

void TestSectionsWindow::aWindowHasNoSearchUnlessItAsksForIt()
{
    QVERIFY(m_window->searchField() == nullptr);
    m_window->enableSearch();
    QVERIFY(m_window->searchField() != nullptr);
}

void TestSectionsWindow::typingLeavesTheSectionsThatMatchAndEmptyingBringsThemBack()
{
    m_window->enableSearch();
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    QTest::keyClicks(m_window->searchField(), QStringLiteral("language"));
    QTRY_COMPARE(shownNames(), QStringList{QStringLiteral("General")});
    QCOMPARE(m_window->currentSection(), 0);
    m_window->searchField()->clear();
    QTRY_COMPARE(shownNames().size(), 3);
}

void TestSectionsWindow::aSubSectionKeepsItsSection()
{
    m_window->enableSearch();
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    QTest::keyClicks(m_window->searchField(), QStringLiteral("folding"));
    QTRY_COMPARE(shownNames(), (QStringList{QStringLiteral("Colours"), QStringLiteral("Margins")}));
}

void TestSectionsWindow::nothingFoundSaysSo()
{
    m_window->enableSearch();
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    QTest::keyClicks(m_window->searchField(), QStringLiteral("xyzzy"));
    QTRY_VERIFY(m_window->nothingFound()->isVisible());
    QVERIFY(shownNames().isEmpty());
}

void TestSectionsWindow::escEmptiesTheField()
{
    m_window->enableSearch();
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    QTest::keyClicks(m_window->searchField(), QStringLiteral("colours"));
    QTest::keyClick(m_window->searchField(), Qt::Key_Escape);
    QVERIFY(m_window->searchField()->text().isEmpty());
    QTRY_COMPARE(shownNames().size(), 3);
}

void TestSectionsWindow::theSearchKeyGoesToTheField()
{
    m_window->enableSearch();
    m_window->setKeys({});
    m_window->show();
    m_window->activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(m_window.get()));
    m_window->sectionList()->setFocus();
    QTest::keyClick(m_window->sectionList(), Qt::Key_F, Qt::ControlModifier);
    QTRY_COMPARE(QApplication::focusWidget(), static_cast<QWidget *>(m_window->searchField()));
}

void TestSectionsWindow::aPairOfKeysRunsItsCommand()
{
    int runs = 0;
    m_window->setKeys({}, {{.keys = QKeySequence(QStringLiteral("Ctrl+K, Ctrl+C")), .run = [&runs] { ++runs; }}});
    m_window->show();
    m_window->activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(m_window.get()));
    m_window->sectionList()->setFocus();
    QTest::keyClick(m_window->sectionList(), Qt::Key_K, Qt::ControlModifier);
    QCOMPARE(runs, 0);
    QTest::keyClick(m_window->sectionList(), Qt::Key_C, Qt::ControlModifier);
    QCOMPARE(runs, 1);
}

void TestSectionsWindow::theSidebarIsInItsOwnBackground()
{
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    QListWidget *list = m_window->sectionList();
    // A row that is not the current one shows the sidebar's own background, not that of every list.
    const int row = list->currentRow() == list->count() - 1 ? 0 : list->count() - 1;
    const QRect place = list->visualItemRect(list->item(row));
    const QImage image = list->viewport()->grab().toImage();
    const QColor shown = image.pixelColor(QPoint(place.left() + 2, place.bottom() - 2) * image.devicePixelRatio());
    const chrono::ColourTable &colours = chrono::coloursOf(list);
    QCOMPARE(shown, colours.colour(chrono::ColourRole::SidebarBackground));
    QVERIFY(colours.colour(chrono::ColourRole::SidebarBackground) != colours.colour(chrono::ColourRole::ListRowBackground));
}

void TestSectionsWindow::theListIsAsWideAsItsLongestName()
{
    const auto back = qScopeGuard([] { chrono::setProgramScale(100); });
    QListWidget *list = m_window->sectionList();
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    // The room a row needs for its whole name, as the style measures it.
    const auto needed = [list](int row, bool isSubSection) {
        return list->sizeHintForIndex(list->model()->index(row, 0)).width() + (isSubSection ? chrono::scaledSize(18) : 0);
    };
    // Short names: 180 at 100%, once the list has its height and knows that it needs no scroll bar.
    QTRY_COMPARE(list->width(), 180);
    // The longest name is once that of a section and once that of a sub-section.
    for (const bool isSubSection : {false, true}) {
        m_window->addSection(isSubSection ? QStringLiteral("A sub-section with a much longer name than that") : QStringLiteral("A section with a long name"),
                             pageWith(QStringLiteral("Words")), isSubSection ? m_colours : -1);
        const int row = isSubSection ? 3 : list->count() - 1;
        for (const int scale : {100, 125, 150}) {
            chrono::setProgramScale(scale);
            QCoreApplication::sendPostedEvents();
            QCoreApplication::processEvents();
            // Nothing is cut off, and no room is left over beyond the least width.
            QTRY_COMPARE(list->width(), std::max(chrono::scaledSize(180), needed(row, isSubSection) + list->width() - list->viewport()->width()));
        }
        chrono::setProgramScale(100);
    }
}

// At its smallest, no page gets a horizontal scroll bar; not either when a page gets wider while the window is open.
void TestSectionsWindow::theWindowIsAsWideAsItsWidestPageNeeds()
{
    auto *wide = new QWidget;
    wide->setMinimumWidth(480);
    const int section = m_window->addSection(QStringLiteral("Wide"), wide);
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    m_window->setCurrentSection(section);
    m_window->resize(m_window->minimumSize());
    QTRY_VERIFY(wide->visibleRegion().boundingRect().width() >= 480);
    wide->setMinimumWidth(540);
    QTRY_VERIFY(wide->visibleRegion().boundingRect().width() >= 540);
}

void TestSectionsWindow::aDividerIsNoSection()
{
    QCOMPARE(m_window->sectionList()->count(), 3);
    m_window->addDivider();
    QCOMPARE(m_window->sectionList()->count(), 3);  // nothing below it yet
    const int last = m_window->addSection(QStringLiteral("Keyboard"), pageWith(QStringLiteral("Keys of the program")));
    QCOMPARE(last, 3);
    QCOMPARE(m_window->sectionCount(), 4);
    m_window->show();
    m_window->activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(m_window.get()));
    QListWidget *list = m_window->sectionList();
    QCOMPARE(shownNames(), (QStringList{QStringLiteral("General"), QStringLiteral("Colours"), QStringLiteral("Margins"), QString(), QStringLiteral("Keyboard")}));
    // The list gives up the room for a scroll bar once the window has its height, and its page follows.
    for (int round = 0; round < 5; ++round) {
        QCoreApplication::sendPostedEvents();
        QCoreApplication::processEvents();
    }
    // A thin line in the colour of a window separator, on the sidebar's own background.
    const QRect place = list->visualItemRect(list->item(3));
    QVERIFY(place.height() < list->visualItemRect(list->item(0)).height());
    const chrono::ColourTable &colours = chrono::coloursOf(list);
    const auto picture = [list, place] { return list->viewport()->grab(place).toImage(); };
    const QImage image = picture();
    int lines = 0;
    for (int y = 0; y < image.height(); ++y)
        lines += image.pixelColor(image.width() / 2, y) == colours.colour(chrono::ColourRole::WindowSeparator) ? 1 : 0;
    QCOMPARE(lines, 1);
    QCOMPARE(image.pixelColor(image.width() / 2, 0), colours.colour(chrono::ColourRole::SidebarBackground));
    // The mouse: no hover and no selection.
    m_window->setCurrentSection(0);
    QTest::mouseMove(list->viewport(), place.center());
    QCoreApplication::processEvents();
    QCOMPARE(picture(), image);
    QTest::mouseClick(list->viewport(), Qt::LeftButton, {}, place.center());
    QCOMPARE(m_window->currentSection(), 0);
    QCOMPARE(list->currentRow(), 0);
    QVERIFY(list->item(0)->isSelected());
    // The keys pass over it, both ways, and those of the list itself too.
    m_window->setCurrentSection(2);
    QVERIFY(m_window->showNextSection(1));
    QCOMPARE(m_window->currentSection(), last);
    QVERIFY(m_window->showNextSection(-1));
    QCOMPARE(m_window->currentSection(), 2);
    list->setFocus();
    QTest::keyClick(list, Qt::Key_Down);
    QCOMPARE(m_window->currentSection(), last);
    QTest::keyClick(list, Qt::Key_Up);
    QCOMPARE(m_window->currentSection(), 2);
    // The section above it goes: the one below it opens.
    m_window->setCurrentSection(0);
    m_window->removeSection(1);
    QCOMPARE(shownNames(), (QStringList{QStringLiteral("General"), QString(), QStringLiteral("Keyboard")}));
    m_window->addSection(QStringLiteral("Mouse"), pageWith(QStringLiteral("Clicks")));
    m_window->removeSection(0);
    QCOMPARE(shownNames(), (QStringList{QStringLiteral("Keyboard"), QStringLiteral("Mouse")}));
    QCOMPARE(m_window->currentSection(), 0);
}

void TestSectionsWindow::aDividerNeedsASectionAboveAndBelow()
{
    m_window->enableSearch();
    m_window->addDivider();
    m_window->addDivider();  // two at one place are one line
    m_window->addSection(QStringLiteral("Keyboard"), pageWith(QStringLiteral("Language of the keys")));
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    QCOMPARE(shownNames().count(QString()), 1);
    QTest::keyClicks(m_window->searchField(), QStringLiteral("language"));
    QTRY_COMPARE(shownNames(), (QStringList{QStringLiteral("General"), QString(), QStringLiteral("Keyboard")}));
    QTest::keyClick(m_window->searchField(), Qt::Key_Down);
    QCOMPARE(m_window->currentSection(), 3);
    m_window->searchField()->setText(QStringLiteral("keys"));
    QTRY_COMPARE(shownNames(), QStringList{QStringLiteral("Keyboard")});
    m_window->searchField()->setText(QStringLiteral("folding"));
    QTRY_COMPARE(shownNames(), (QStringList{QStringLiteral("Colours"), QStringLiteral("Margins")}));
    m_window->searchField()->setText(QStringLiteral("xyzzy"));
    QTRY_VERIFY(m_window->nothingFound()->isVisible());
    QVERIFY(shownNames().isEmpty());
    m_window->searchField()->clear();
    QTRY_COMPARE(shownNames().size(), 5);
}

void TestSectionsWindow::aDividerFollowsTheScaling()
{
    m_window->addDivider();
    m_window->addSection(QStringLiteral("Keyboard"), pageWith(QStringLiteral("Keys")));
    m_window->show();
    QVERIFY(QTest::qWaitForWindowExposed(m_window.get()));
    const auto restore = qScopeGuard([] { chrono::setProgramScale(100); });
    const auto height = [this] { return m_window->sectionList()->visualItemRect(m_window->sectionList()->item(3)).height(); };
    const int full = height();
    QVERIFY(full > 0);
    for (const int percent : {50, 150, 200}) {
        chrono::setProgramScale(percent);
        QTRY_COMPARE(height(), qRound(full * percent / 100.0));
    }
}

QTEST_MAIN(TestSectionsWindow)

#include "test_sections_window.moc"
