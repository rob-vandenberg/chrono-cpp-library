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

class QToolButton;
class QWidget;

// --- Version ------------------------------------------------------------
// more_button.h 3.1.25

// --- Version history ----------------------------------------------------
// v3.1.25: Initial release: the 3-dot menu button of both sample windows

// The flat 3-dot button "More" with its menu Export... and Import..., as both sample windows show it.
QToolButton* makeMoreButton(QWidget* parent);
