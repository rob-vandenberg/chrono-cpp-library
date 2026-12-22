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
// sample_about.h 4.0.65

// --- Version history ----------------------------------------------------
// v4.0.65: It can stand on its own, for the button About box (D-057)
// v3.1.49: New: the sample About window (D-038)

// Shows the library's About window over `window`, about the editor itself, as a sample: a click on any part of it shows
// its colours. Its buttons, its link, Esc and Enter leave it open; only the close button of its title bar closes it, and
// it closes with `window`. When it is open already, it comes to the front.
void showSampleAbout(QWidget* window);

// The same window without a window it belongs to (D-057): in the middle of the screen `editor` is on, and it stays open when the
// sample main window closes. Open already, also over the sample main window, it comes to the front and stands on its own.
void showSampleAboutAlone(const QWidget* editor);

// Whether `window` is the sample About window.
bool isSampleAbout(const QWidget* window);

// Closes it, when it is open.
void closeSampleAbout();
