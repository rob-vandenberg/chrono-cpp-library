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

// --- Version ------------------------------------------------------------
// title_bar_buttons.h 6.0.82

// --- Version history ----------------------------------------------------
// v6.0.82: Initial release (D-075)

class QWidget;

namespace chrono {

// Leaves the minimize button out of the title bar of `window`, before it is shown. KWin gives that button to every window of the
// usual types, whatever the window asks for; the type "utility" has none. The one place that chooses that type, and only for KWin
// on X11: other window managers do as the window says, and on Wayland there is no way. Such a window isn't in Alt+Tab.
// CDialog and CWindowBlocker::ask() call it by themselves.
void leaveOutMinimizeButton(QWidget* window);

} // namespace chrono
