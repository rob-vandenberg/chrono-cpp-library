// SPDX-License-Identifier: AGPL-3.0-only
//
// The look of the library: what a program calls once to use it.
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
// library_look.h 1.0.0

// --- Version history ----------------------------------------------------
// v1.0.0: Initial release

namespace chrono {

// Hands the library's own look to its classes, once, after the QApplication is made and the program's resources are in:
// the program font Noto Sans 10 pt,
// CWindowLook (scaling, the frame colour, icons and the window place), CMessageBox (scaling and icons) and
// CPopupPlacement. A program that wants another part calls CWindowLook::setParts() or CMessageBox's setters after it.
void useLibraryLook();

} // namespace chrono
