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
// sample_about.h 3.1.49

// --- Version history ----------------------------------------------------
// v3.1.49: New: the sample About window (D-038)

// Shows the library's About window over `window`, about the editor itself, as a sample: a click on any part of it shows
// its colours. Its buttons, its link, Esc and Enter leave it open; only the close button of its title bar closes it, and
// it closes with `window`. When it is open already, it comes to the front.
void showSampleAbout(QWidget* window);
