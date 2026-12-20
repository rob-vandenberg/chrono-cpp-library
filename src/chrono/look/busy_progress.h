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

class QProgressBar;
class QWidget;

// --- Version ------------------------------------------------------------
// busy_progress.h 3.1.37

// --- Version history ----------------------------------------------------
// v3.1.37: New: a busy progress bar's block moves

namespace chrono {

// A progress bar with no known end (its maximum not above its minimum) shows a block that moves across it while it
// is shown. The style calls this for every progress bar; calling it again changes nothing.
void animateWhenBusy(QProgressBar* bar);

// How far the block of a busy progress bar has moved: the steps taken since it started moving; 0 for any other widget.
int busyStep(const QWidget* bar);

} // namespace chrono
