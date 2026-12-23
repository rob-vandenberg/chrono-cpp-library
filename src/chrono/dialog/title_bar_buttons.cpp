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

#include "chrono/dialog/title_bar_buttons.h"

#include <QGuiApplication>
#include <QWidget>

#ifdef Q_OS_LINUX
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#endif

// --- Version ------------------------------------------------------------
// title_bar_buttons.cpp 6.0.82

// --- Version history ----------------------------------------------------
// v6.0.82: Initial release (D-075)

namespace {

bool isKWinOnX11()
{
#ifdef Q_OS_LINUX
    static const bool isIt = QGuiApplication::platformName() == QLatin1String("xcb")
                             && QDBusConnection::sessionBus().isConnected()
                             && QDBusConnection::sessionBus().interface()->isServiceRegistered(QStringLiteral("org.kde.KWin"));
    return isIt;
#else
    return false;
#endif
}

} // namespace

void chrono::leaveOutMinimizeButton(QWidget* window)
{
    window->setAttribute(Qt::WA_X11NetWmWindowTypeUtility, isKWinOnX11());
}
