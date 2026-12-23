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

#include <QDialog>

// --- Version ------------------------------------------------------------
// c_dialog.h 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: New: what dialog boxes and windows share (D-070)

// What every dialog box (CDialogBox) and every window built on QDialog (CDialogWindow) share: the UI scaling, the
// spacing standard, and the main application window. How it is shown is QDialog's: exec(), open() or show().
class CDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CDialog(QWidget* parent = nullptr);

    // The spacing standard, in pixels at 100%.
    static constexpr int edge = 12;          // around the contents, on all four sides
    static constexpr int besideIcon = 18;    // between an icon and the text
    static constexpr int betweenParts = 6;
    static constexpr int aboveButtons = 24;  // between the lowest of the contents and the buttons

    // A size at 100% as it is at the UI scaling in use.
    static int scaled(int pixelsAtFullSize);
    // The main application window, also when Settings or another window opened this one. Null when there is none.
    QWidget* mainWindow() const;
};
