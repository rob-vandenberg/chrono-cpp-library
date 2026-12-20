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
// sample_message.h 3.1.38

// --- Version history ----------------------------------------------------
// v3.1.38: New: the sample message boxes do not block, and only their close button closes them (D-027)

// The kinds of message box the sample main window shows, in the order of its Dialogs menu.
enum class SampleMessage { Information, Question, Discard, Warning, Critical };

// Shows a sample message box of `kind` over `window`, as the program shows it, but without blocking: the editor and
// the sample windows stay usable, and a click on any part of it shows its colours. Its buttons, Esc and Enter leave
// it open; only the close button of its title bar closes it, and it closes with `window`. One box of each kind: when
// it is open already, it comes to the front.
void showSampleMessage(QWidget* window, SampleMessage kind);
