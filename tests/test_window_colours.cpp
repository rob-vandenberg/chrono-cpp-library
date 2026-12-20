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
#include "chrono/look/scaled_style.h"
#include "chrono/look/theme.h"
#include "chrono/look/window_colours.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QStyleFactory>
#include <QTest>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// test_window_colours.cpp 3.1.35

// --- Version history ----------------------------------------------------
// v3.1.35: The palette Base is the list row background
// v3.0.12: Initial release: a window keeps colours of its own, the others follow the theme

using namespace chrono;

class TestWindowColours : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanup();
    void aWindowWithColoursOfItsOwnKeepsThem();
    void aChildAddedLaterTakesTheWindowsColours();
    void aDropdownListTakesTheWindowsMenuColours();
    void theOtherWindowsFollowTheTheme();
    void theColoursOfAWindowCanBeChangedAgain();
};

void TestWindowColours::initTestCase()
{
    QApplication::setStyle(new ScaledStyle(QStyleFactory::create(QStringLiteral("Fusion"))));
    useTheme(Theme::Light);
}

void TestWindowColours::cleanup()
{
    useTheme(Theme::Light);
}

void TestWindowColours::aWindowWithColoursOfItsOwnKeepsThem()
{
    QWidget window;
    auto *button = new QPushButton(QStringLiteral("OK"), &window);
    giveOwnColours(&window, ColourTable::dark());
    window.resize(200, 80);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QVERIFY(coloursOf(button).isDark());
    QCOMPARE(window.palette().color(QPalette::Window), ColourTable::dark().colour(ColourRole::WindowBackground));
    // The button is painted from the window's table, while the program stays light.
    QVERIFY(!coloursOf(nullptr).isDark());
    button->resize(120, 40);
    const QImage drawn = button->grab().toImage();
    const QColor face = drawn.pixelColor(10, drawn.height() / 2);
    QVERIFY2(face.lightness() < 100, qPrintable(face.name()));
}

void TestWindowColours::aChildAddedLaterTakesTheWindowsColours()
{
    QWidget window;
    auto *layout = new QVBoxLayout(&window);
    giveOwnColours(&window, ColourTable::dark());
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    auto *group = new QWidget;
    auto *field = new QLineEdit(group);
    layout->addWidget(group);
    group->show();
    QVERIFY(coloursOf(group).isDark());
    QVERIFY(coloursOf(field).isDark());
    // A child of that child, added after it.
    auto *later = new QLineEdit(group);
    later->show();
    QVERIFY(coloursOf(later).isDark());
    QCOMPARE(later->palette().color(QPalette::Base), ColourTable::dark().colour(ColourRole::ListRowBackground));
}

void TestWindowColours::aDropdownListTakesTheWindowsMenuColours()
{
    QWidget window;
    auto *dropdown = new QComboBox(&window);
    dropdown->addItem(QStringLiteral("DD-MM-YYYY"));
    giveOwnColours(&window, ColourTable::dark());
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QAbstractItemView *list = dropdown->view();
    list->window()->ensurePolished();
    list->ensurePolished();
    QVERIFY(coloursOf(list).isDark());
    QCOMPARE(list->palette().color(QPalette::Base), ColourTable::dark().colour(ColourRole::MenuBackground));
}

void TestWindowColours::theOtherWindowsFollowTheTheme()
{
    QWidget own;
    QWidget other;
    auto *ownButton = new QPushButton(&own);
    auto *otherButton = new QPushButton(&other);
    giveOwnColours(&own, ColourTable::light());
    useTheme(Theme::Dark);
    QCoreApplication::sendPostedEvents();
    QVERIFY(coloursOf(otherButton).isDark());
    QVERIFY(!coloursOf(ownButton).isDark());
    QCOMPARE(own.palette().color(QPalette::Window), ColourTable::light().colour(ColourRole::WindowBackground));
    QCOMPARE(other.palette().color(QPalette::Window), ColourTable::dark().colour(ColourRole::WindowBackground));
}

void TestWindowColours::theColoursOfAWindowCanBeChangedAgain()
{
    QWidget window;
    auto *button = new QPushButton(&window);
    giveOwnColours(&window, ColourTable::dark());
    ColourTable edited = ColourTable::dark();
    edited.setColour(ColourRole::WindowBackground, Qt::darkRed);
    giveOwnColours(&window, edited);
    QCOMPARE(coloursOf(button).colour(ColourRole::WindowBackground), QColor(Qt::darkRed));
    QCOMPARE(window.palette().color(QPalette::Window), QColor(Qt::darkRed));
    QCOMPARE(window.findChildren<QObject *>(QStringLiteral("chronoOwnColours"), Qt::FindDirectChildrenOnly).size(), 1);
}

QTEST_MAIN(TestWindowColours)
#include "test_window_colours.moc"
