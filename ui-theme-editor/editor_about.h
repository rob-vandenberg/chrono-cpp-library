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

#include "chrono/about_box/c_about_box.h"

class QSettings;

// --- Version ------------------------------------------------------------
// editor_about.h 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: The About window keeps its size and place (D-070)
// v4.0.55: Initial release: the About window of the editor (D-048)

// What an About window says about the editor, with the information icon and the border in the colours of `window`.
CAboutBox::Program editorProgram(QWidget* window);

// The About window of the editor over `editor`, in its own colours. It does not block; a second time it comes to the front.
// Its size and place are kept in `settings`, if any.
void showEditorAbout(QWidget* editor, QSettings* settings);
// Closes it, when it is open.
void closeEditorAbout(const QWidget* editor);
