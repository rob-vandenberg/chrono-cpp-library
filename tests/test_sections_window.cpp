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

#include <QApplication>
#include <QLabel>
#include <QListWidget>
#include <QSettings>
#include <QTemporaryDir>
#include <QVBoxLayout>
#include <QtTest>

#include <memory>

// --- Version ------------------------------------------------------------
// test_sections_window.cpp 1.1.1

// --- Version history ----------------------------------------------------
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

QTEST_MAIN(TestSectionsWindow)

#include "test_sections_window.moc"
