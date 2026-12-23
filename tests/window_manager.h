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

#pragma once

#include <QImage>
#include <QObject>
#include <QRect>
#include <QString>
#include <QStringList>

#include <optional>

class QWidget;

// --- Version ------------------------------------------------------------
// window_manager.h 6.0.82

// --- Version history ----------------------------------------------------
// v6.0.82: Initial release: what KWin really gives a window (D-075)

// Asks the KWin of the test screen (under_kwin.sh) what it made of a window of this program. A flag of Qt proves
// nothing: only the window manager says which buttons a title bar has.
struct TitleBar {
    bool canMinimize = false;
    bool canMaximize = false;
    bool canClose = false;
    QRect frame;     // on the screen, the title bar included
    QRect contents;
    QString caption;
};

namespace window_manager {

// None when KWin doesn't know the window within a few seconds.
std::optional<TitleBar> titleBarOf(QWidget* window);
// The window as it is on the screen, its title bar included; null when KWin can't take pictures, as on the
// virtual screen of Wayland.
QImage pictureOf(QWidget* window);
// The titles of the windows on the screen, of every program, from the back to the front; a minimized one is not there.
QStringList stack();
// As a click on its entry in the task bar: KWin refuses a program that brings its own window in front of another one.
void bringToFront(const QWidget* window);
// X11 only: the lines of xprop for _MOTIF_WM_HINTS and _NET_WM_ALLOWED_ACTIONS.
QString propertiesOf(QWidget* window);

} // namespace window_manager
