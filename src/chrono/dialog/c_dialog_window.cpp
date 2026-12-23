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

#include "chrono/dialog/c_dialog_window.h"

#include "chrono/look/main_window.h"
#include "chrono/look/window_place.h"

#include <QShowEvent>

// --- Version ------------------------------------------------------------
// c_dialog_window.cpp 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: New: every window built on QDialog (D-070)

namespace {

constexpr Qt::WindowFlags usualFlags = Qt::Window | Qt::WindowTitleHint | Qt::WindowSystemMenuHint | Qt::WindowMinMaxButtonsHint
                                       | Qt::WindowCloseButtonHint;

} // namespace

CDialogWindow::CDialogWindow(QWidget* parent)
    : CDialog(parent)
{
    setWindowFlags(usualFlags);
    setSizeGripEnabled(false);
}

void CDialogWindow::keepPlace(QSettings& settings, const QString& key, QSize first, QSize smallest)
{
    auto* place = new chrono::WindowPlace(this, settings, key, first, smallest);
    place->openOnMainApplicationWindow();
}

void CDialogWindow::setStaysOnTop(bool staysOnTop)
{
    Qt::WindowFlags flags = usualFlags;
    flags.setFlag(Qt::WindowStaysOnTopHint, staysOnTop);
    flags.setFlag(Qt::WindowMinimizeButtonHint, !staysOnTop);
    setWindowFlags(flags);
}

void CDialogWindow::showEvent(QShowEvent* event)
{
    // A place that was kept, or that the user or the program gave it, stands already.
    if (!event->spontaneous() && !testAttribute(Qt::WA_Moved))
        chrono::centreOnMainWindow(this, mainWindow());
    CDialog::showEvent(event);
}
