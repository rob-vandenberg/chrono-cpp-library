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

#include "chrono/dialog/c_dialog.h"

#include "chrono/look/main_window.h"
#include "chrono/look/program_scale.h"

// --- Version ------------------------------------------------------------
// c_dialog.cpp 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: New: what dialog boxes and windows share (D-070)

CDialog::CDialog(QWidget* parent)
    : QDialog(parent)
{
}

int CDialog::scaled(int pixelsAtFullSize)
{
    return chrono::scaledSize(pixelsAtFullSize);
}

QWidget* CDialog::mainWindow() const
{
    return chrono::mainWindowOf(this);
}
