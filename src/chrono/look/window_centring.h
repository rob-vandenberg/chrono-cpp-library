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

class QWidget;

// --- Version ------------------------------------------------------------
// window_centring.h 7.0.83

// --- Version history ----------------------------------------------------
// v7.0.83: Files with clear names and places (D-076)
// v5.1.75: New: the main application window of a window; centreOnMainWindow comes from fixed_dialog.h

namespace chrono {

// The main application window, which every dialog box opens centred on: the last window that is reached from parent to
// parent, so also from a box that Settings opened. Null when the window has no parent.
QWidget* mainWindowOf(const QWidget* window);
// Names it for a window that has no parent, and for every window opened from that one.
void setMainWindowOf(QWidget* window, QWidget* mainWindow);

// A window centred on its parent, or on the screen while that is not visible.
void centreOnMainWindow(QWidget* shown);
// The same on `main`, or on the screen when it is null or not visible.
void centreOnMainWindow(QWidget* shown, const QWidget* main);

} // namespace chrono
