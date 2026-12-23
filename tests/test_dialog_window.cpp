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

#include "chrono/about_box/c_about_box.h"
#include "chrono/dialog/c_dialog_window.h"
#include "chrono/look/library_look.h"

#include <QGuiApplication>
#include <QMainWindow>
#include <QScreen>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>

#include <cstdlib>

// --- Version ------------------------------------------------------------
// test_dialog_window.cpp 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: Initial release: CDialogWindow, and the About box on it (D-070)

namespace {

bool isCentredOn(const QWidget &window, const QRect &over)
{
    const QPoint off = window.geometry().center() - over.center();
    return std::abs(off.x()) <= 1 && std::abs(off.y()) <= 1;
}

} // namespace

class TestDialogWindow : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase() { chrono::useLibraryLook(); }

    void itCanBeResizedMinimizedAndMaximized();
    void itOpensCentredAndThenWhereItWasLeft();
    void itKeepsItsPlaceForTheNextStart();
    void theAboutBoxIsOne();
};

void TestDialogWindow::itCanBeResizedMinimizedAndMaximized()
{
    CDialogWindow window;
    QVERIFY(window.windowFlags().testFlag(Qt::WindowMinimizeButtonHint));
    QVERIFY(window.windowFlags().testFlag(Qt::WindowMaximizeButtonHint));
    QVERIFY(window.windowFlags().testFlag(Qt::WindowCloseButtonHint));
    QVERIFY(window.maximumWidth() > window.minimumWidth());
    // On top it has no minimize button.
    window.setStaysOnTop(true);
    QVERIFY(window.windowFlags().testFlag(Qt::WindowStaysOnTopHint));
    QVERIFY(!window.windowFlags().testFlag(Qt::WindowMinimizeButtonHint));
    QVERIFY(window.windowFlags().testFlag(Qt::WindowMaximizeButtonHint));
}

void TestDialogWindow::itOpensCentredAndThenWhereItWasLeft()
{
    QMainWindow main;
    main.setGeometry(100, 80, 600, 460);
    main.show();
    CDialogWindow window(&main);
    window.resize(300, 200);
    window.show();
    QVERIFY(isCentredOn(window, main.geometry()));
    window.move(20, 30);
    window.resize(320, 220);
    window.hide();
    window.show();
    QCOMPARE(window.pos(), QPoint(20, 30));
    QCOMPARE(window.size(), QSize(320, 220));
    main.hide();
    CDialogWindow onScreen(&main);
    onScreen.resize(300, 200);
    onScreen.show();
    QVERIFY(isCentredOn(onScreen, QGuiApplication::primaryScreen()->availableGeometry()));
}

void TestDialogWindow::itKeepsItsPlaceForTheNextStart()
{
    QTemporaryDir folder;
    QSettings settings(folder.filePath(QStringLiteral("places.ini")), QSettings::IniFormat);
    QMainWindow main;
    main.setGeometry(100, 80, 600, 460);
    main.show();
    // Opened from another window: the first time on the main window all the same.
    QWidget other(&main, Qt::Window);
    other.setGeometry(0, 0, 200, 200);
    other.show();
    QRect left;
    {
        CDialogWindow window(&other);
        window.resize(300, 200);
        window.keepPlace(settings, QStringLiteral("test-window"));
        window.show();
        QVERIFY(isCentredOn(window, main.geometry()));
        window.setGeometry(40, 50, 360, 240);
        left = window.geometry();
        window.close();
    }
    CDialogWindow again(&other);
    again.resize(300, 200);
    again.keepPlace(settings, QStringLiteral("test-window"));
    again.show();
    QCOMPARE(again.geometry(), left);
}

void TestDialogWindow::theAboutBoxIsOne()
{
    QMainWindow main;
    main.setGeometry(100, 80, 760, 560);
    main.show();
    CAboutBox box({.displayName = QStringLiteral("Example"), .version = QStringLiteral("1.0.0"), .firstReleaseYear = 2026, .repositoryUrl = {},
                   .icon = {}, .licenseFile = {}}, &main);
    QVERIFY(qobject_cast<CDialogWindow *>(&box) != nullptr);
    box.show();
    QVERIFY(isCentredOn(box, main.geometry()));
    QCOMPARE(box.size(), QSize(640, 480));
    QVERIFY(!box.isModal());
}

QTEST_MAIN(TestDialogWindow)

#include "test_dialog_window.moc"
