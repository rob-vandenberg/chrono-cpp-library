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

#include <QSize>

class QSettings;
class QWidget;

// --- Version ------------------------------------------------------------
// window_layout.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v4.0.59: The colour editor 825 wide, for the usual margins of its group boxes (D-051)
// v4.0.58: The colour editor 800 wide, for the column with "Sample text" (D-051)
// v4.0.54: The colour editor 705 wide, as it opened with its row of buttons
// v3.1.15: The colour editor 601 wide, so its top row holds the Main window and Settings window buttons
// v3.1.14: Initial release: the first layout of the three windows

// The colour editor's size at the first start, at 100%, its title bar included.
inline constexpr QSize editorFirstSize{825, 785};

// The colour editor keeps its size and place in `settings`, as the sample windows do.
void keepEditorPlace(QWidget* editor, QSettings& settings);

// Where the three windows open while none has a kept place: the colour editor at the left, the sample Preferences window
// at the top right, the sample main window in front of it, lower and further left. On Wayland the desktop places
// windows: there only the sizes apply.
void placeAtFirstStart(QWidget* editor, QWidget* settingsWindow, QWidget* mainWindow);
