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

#include <QApplication>
#include <QMenu>
#include <QScreen>
#include <QTimer>
#include <QWidget>
#include <QtTest>

// --- Version ------------------------------------------------------------
// test_popup_placement.cpp 4.0.61

// --- Version history ----------------------------------------------------
// v4.0.61: A menu that is not a popup window opens in the same place
// v1.1.1: Initial release: menus open inside their window, in a window of its own

class TestPopupPlacement : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();
    void cleanup();
    void aMenuWithRoomOpensWhereItIsAsked();
    void nearTheBottomRightItOpensUpwardsAndToTheLeft();
    void aMenuInAWindowOfAnotherKindOpensInTheSamePlace();

private:
    // Opens the menu at `asked` and gives back the place it was shown at.
    QRect openAt(QMenu &menu, QPoint asked);

    QWidget *m_window = nullptr;
};

void TestPopupPlacement::initTestCase()
{
    chrono::useLibraryLook();
}

void TestPopupPlacement::init()
{
    m_window = new QWidget;
    const QRect screen = QGuiApplication::primaryScreen()->availableGeometry();
    m_window->setGeometry(screen.center().x() - 200, screen.center().y() - 150, 400, 300);
    m_window->show();
    m_window->activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(m_window));
}

void TestPopupPlacement::cleanup()
{
    delete m_window;
    m_window = nullptr;
}

QRect TestPopupPlacement::openAt(QMenu &menu, QPoint asked)
{
    QRect shown;
    QTimer::singleShot(0, &menu, [&menu, &shown] {
        shown = menu.geometry();
        menu.close();
    });
    menu.exec(asked);
    return shown;
}

void TestPopupPlacement::aMenuWithRoomOpensWhereItIsAsked()
{
    QMenu menu(m_window);
    for (int item = 0; item < 4; ++item)
        menu.addAction(QStringLiteral("Item %1").arg(item));
    const QPoint asked = m_window->mapToGlobal(QPoint(20, 20));
    QCOMPARE(openAt(menu, asked).topLeft(), asked);
}

void TestPopupPlacement::nearTheBottomRightItOpensUpwardsAndToTheLeft()
{
    QMenu menu(m_window);
    for (int item = 0; item < 4; ++item)
        menu.addAction(QStringLiteral("Item %1").arg(item));
    const QPoint inWindow(m_window->width() - 10, m_window->height() - 10);
    QTest::mouseClick(m_window, Qt::RightButton, {}, inWindow);
    const QPoint asked = m_window->mapToGlobal(inWindow);
    const QRect shown = openAt(menu, asked);
    QCOMPARE(shown.bottom() + 1, asked.y());
    QCOMPARE(shown.right() + 1, asked.x());
    QVERIFY(m_window->frameGeometry().contains(shown));
}

void TestPopupPlacement::aMenuInAWindowOfAnotherKindOpensInTheSamePlace()
{
    for (const QPoint inWindow : {QPoint(20, 20), QPoint(m_window->width() - 10, m_window->height() - 10)}) {
        QTest::mouseClick(m_window, Qt::RightButton, {}, inWindow);
        const QPoint asked = m_window->mapToGlobal(inWindow);
        QList<QRect> places;
        for (const bool isPopup : {true, false}) {
            QMenu menu(m_window);
            for (int item = 0; item < 4; ++item)
                menu.addAction(QStringLiteral("Item %1").arg(item));
            if (!isPopup)
                menu.setWindowFlags(Qt::Tool | Qt::FramelessWindowHint);
            menu.popup(asked);
            places.append(menu.geometry());
            menu.close();
        }
        QCOMPARE(places.constLast(), places.constFirst());
    }
}

QTEST_MAIN(TestPopupPlacement)

#include "test_popup_placement.moc"
