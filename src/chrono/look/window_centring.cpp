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

#include "chrono/look/window_centring.h"

#include <QGuiApplication>
#include <QPointer>
#include <QScreen>
#include <QVariant>
#include <QWidget>

// --- Version ------------------------------------------------------------
// window_centring.cpp 7.0.83

// --- Version history ----------------------------------------------------
// v7.0.83: Files with clear names and places (D-076)
// v5.1.75: New: the main application window of a window; centreOnMainWindow comes from fixed_dialog.cpp

namespace chrono {

namespace {

constexpr const char* mainWindowName = "chronoMainWindow";

} // namespace

QWidget* mainWindowOf(const QWidget* window)
{
    QWidget* main = nullptr;
    for (const QWidget* each = window; each != nullptr; each = main) {
        if (const QVariant named = each->property(mainWindowName); named.isValid())
            return named.value<QPointer<QWidget>>();
        if (each->parentWidget() == nullptr)
            break;
        main = each->parentWidget()->window();
    }
    return main;
}

void setMainWindowOf(QWidget* window, QWidget* mainWindow)
{
    window->setProperty(mainWindowName, QVariant::fromValue(QPointer<QWidget>(mainWindow)));
}

void centreOnMainWindow(QWidget* shown)
{
    centreOnMainWindow(shown, shown->parentWidget() != nullptr ? shown->parentWidget()->window() : nullptr);
}

void centreOnMainWindow(QWidget* shown, const QWidget* main)
{
    // Measured by the content only, never the title bar and frame, which the desktop's theme and settings change: the
    // window's content centred on the main window's content (the owner, changelist DN).
    QRect over;
    if (main != nullptr && main->isVisible() && !main->isMinimized()) {
        over = main->geometry();
    } else if (const QScreen* screen = QGuiApplication::primaryScreen()) {
        over = screen->availableGeometry();
    }
    if (!over.isValid()) {
        return;
    }
    const QSize content = shown->size();
    shown->setGeometry(QRect(over.center() - QPoint(content.width() / 2, content.height() / 2), content));
}

} // namespace chrono
