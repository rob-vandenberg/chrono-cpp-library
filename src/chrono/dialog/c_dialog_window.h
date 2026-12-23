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

#include "chrono/dialog/c_dialog.h"

#include <QSize>

class QSettings;

// --- Version ------------------------------------------------------------
// c_dialog_window.h 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: New: every window built on QDialog (D-070)

// A window built on QDialog, such as CAboutBox: it can be resized, minimized and maximized. The first time it opens
// centred on the main application window, or on the screen while that is not visible; after that where and as large as
// the user left it.
class CDialogWindow : public CDialog
{
    Q_OBJECT

public:
    explicit CDialogWindow(QWidget* parent = nullptr);

    // Keeps its size, at 100%, and its place under `key`, also for the next start. Called once its contents are there.
    // `first` and `smallest` are at 100%, the title bar included; an empty one is the window's own.
    void keepPlace(QSettings& settings, const QString& key, QSize first = {}, QSize smallest = {});
    // A window that stays on top has no minimize button. Called before it is shown.
    void setStaysOnTop(bool staysOnTop);

protected:
    void showEvent(QShowEvent* event) override;
};
