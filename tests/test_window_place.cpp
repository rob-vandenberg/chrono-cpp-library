// SPDX-License-Identifier: AGPL-3.0-only
//
// Test of the place a window opens at, with a real title bar, in every Chrono program.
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

#include "chrono/look/window_place.h"

#include <QDialog>
#include <QProcess>
#include <QSettings>
#include <QTemporaryDir>
#include <QWindow>
#include <QtTest>

#include <memory>

// --- Version ------------------------------------------------------------
// test_window_place.cpp 7.1.114

// --- Version history ----------------------------------------------------
// v7.1.114: Initial release

// Runs on a closed screen with a real window manager on X11, which gives the title bar.
class TestWindowPlace : public QObject
{
    Q_OBJECT

private slots:
    void aWindowOpensWhereItWasLeft();
    void aTitleBarThatComesLateCounts();
};

namespace {

const QString position = QStringLiteral("window-position");

std::unique_ptr<QDialog> opened(QSettings &settings)
{
    auto window = std::make_unique<QDialog>();
    window->resize(441, 205);
    chrono::keepPlaceOfDialog(window.get(), settings, QStringLiteral("window"));
    window->show();
    return window;
}

} // namespace

void TestWindowPlace::aWindowOpensWhereItWasLeft()
{
    const QTemporaryDir folder;
    QSettings settings(folder.filePath(QStringLiteral("place.conf")), QSettings::IniFormat);
    QPoint first;
    for (int time = 0; time < 3; ++time) {
        const std::unique_ptr<QDialog> window = opened(settings);
        QTRY_VERIFY(window->windowHandle()->frameMargins().top() > 0);
        if (time == 0)
            QTRY_VERIFY(window->windowHandle()->framePosition().x() > 0);
        else
            QTRY_COMPARE(window->windowHandle()->framePosition(), first);
        first = window->windowHandle()->framePosition();
        window->close();
        QCOMPARE(settings.value(position).toPoint(), first);
    }
}

// On a busy computer the window manager tells the size of the title bar after the last move of the window. The place that is kept is right then too.
void TestWindowPlace::aTitleBarThatComesLateCounts()
{
    const QTemporaryDir folder;
    QSettings settings(folder.filePath(QStringLiteral("place.conf")), QSettings::IniFormat);
    const std::unique_ptr<QDialog> window = opened(settings);
    QTRY_VERIFY(window->windowHandle()->frameMargins().top() > 0);
    QTRY_VERIFY(window->isActiveWindow());
    const int height = window->windowHandle()->frameMargins().top() + 24;
    // What the window manager says, said once more.
    QCOMPARE(QProcess::execute(QStringLiteral("xprop"), {QStringLiteral("-id"), QString::number(window->winId()), QStringLiteral("-f"), QStringLiteral("_NET_FRAME_EXTENTS"),
                                                         QStringLiteral("32c"), QStringLiteral("-set"), QStringLiteral("_NET_FRAME_EXTENTS"), QStringLiteral("0,0,%1,0").arg(height)}),
             0);
    QTRY_COMPARE(window->windowHandle()->frameMargins().top(), height);
    QCOMPARE(chrono::frameAround(window.get()), QSize(0, height));
    window->close();
    QCOMPARE(settings.value(position).toPoint(), window->geometry().topLeft() - QPoint(0, height));
}

QTEST_MAIN(TestWindowPlace)
#include "test_window_place.moc"
