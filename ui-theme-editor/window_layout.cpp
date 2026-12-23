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


#include "window_layout.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/window_place.h"

#include <QGuiApplication>
#include <QScreen>
#include <QSettings>
#include <QWidget>

#include <algorithm>

// --- Version ------------------------------------------------------------
// window_layout.cpp 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v3.1.35: The sample main window beside the editor as wide as it opens
// v3.1.14: Initial release: the first layout of the three windows

using chrono::scaledSize;

namespace {

// At 100%, as in the owner's picture of the first layout.
constexpr int settingsFirstWidth = 900;   // the sample Preferences window's first width, its frame included
constexpr int mainBesideEditor = 39;      // between the colour editor's right edge and the sample main window
constexpr int mainBelowSettings = 142;    // between the top of the sample Preferences window and the sample main window

} // namespace

void keepEditorPlace(QWidget* editor, QSettings& settings)
{
    new chrono::WindowPlace(editor, settings, QStringLiteral("colour-editor-window"), editorFirstSize);
}

void placeAtFirstStart(QWidget* editor, QWidget* settingsWindow, QWidget* mainWindow)
{
    const QScreen* screen = QGuiApplication::primaryScreen();
    if (screen == nullptr)
        return;
    const QRect room = screen->availableGeometry();
    chrono::WindowPlace::setFirstPlace(editor, room.topLeft());
    chrono::WindowPlace::setFirstPlace(settingsWindow, QPoint(room.right() + 1 - scaledSize(settingsFirstWidth), room.top()));
    // Beside the editor as wide as it opens: its first width, or more when its top row needs more.
    const int editorWidth = std::max(scaledSize(editorFirstSize.width()), editor->minimumSizeHint().width());
    chrono::WindowPlace::setFirstPlace(
        mainWindow, QPoint(room.left() + editorWidth + scaledSize(mainBesideEditor), room.top() + scaledSize(mainBelowSettings)));
}
