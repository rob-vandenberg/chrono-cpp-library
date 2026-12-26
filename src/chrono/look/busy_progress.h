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
// busy_progress.h 7.1.106

// --- Version history ----------------------------------------------------
// v7.1.106: Moving stripes in a busy progress bar, and such a bar while an update is installed
// v3.1.37: New: a busy progress bar's block moves

namespace chrono {

// A progress bar with no known end (its maximum not above its minimum) is full of diagonal stripes that move along it
// while it is shown. The style calls this for every progress bar; calling it again changes nothing.
void animateWhenBusy(QProgressBar* bar);

// The way of the stripes from one to the place of the next, in steps.
inline constexpr int busySteps = 40;
// How far the stripes of a busy progress bar have moved: the steps taken since they started moving; 0 for any other widget.
int busyStep(const QWidget* bar);

} // namespace chrono
