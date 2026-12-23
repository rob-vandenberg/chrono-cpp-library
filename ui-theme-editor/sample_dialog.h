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

#include <QCloseEvent>
#include <QEvent>
#include <QWidget>

#include <utility>

// --- Version ------------------------------------------------------------
// sample_dialog.h 5.1.79

// --- Version history ----------------------------------------------------
// v5.1.79: Dialogs with our own modal (D-073)
// v4.0.65: A sample dialog can stand on its own (D-057)
// v3.1.49: New: what every sample dialog does, from sample_message.cpp (D-027, D-038)

// A dialog of the library that a click explores: it does not block, its buttons, Esc and Enter leave it open, and only
// the close button of its title bar closes it; it closes with the window it belongs to, if any.
template <class Dialog>
class SampleDialog : public Dialog
{
public:
    // `window`: the window it belongs to, or none; the other arguments are the dialog's own, without its parent.
    template <class... Arguments>
    explicit SampleDialog(QWidget* window, Arguments&&... arguments)
        : Dialog(std::forward<Arguments>(arguments)..., window)
    {
        if constexpr (requires { this->setBlocking(false); }) {
            this->setBlocking(false);
        } else {  // a CMessageBox
            this->setModal(false);
            this->setWindowModality(Qt::NonModal);
        }
        if (window != nullptr)
            window->installEventFilter(this);
    }

    // A button, Esc and Enter end a dialog through here: the sample stays open.
    void done(int) override {}

protected:
    // The close button of the title bar: the only way it closes.
    void closeEvent(QCloseEvent* event) override
    {
        event->accept();
        this->deleteLater();
    }

    // It closes with the window it belongs to.
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (this->parent() != nullptr && watched == this->parent() && (event->type() == QEvent::Close || event->type() == QEvent::Hide))
            this->close();
        return false;
    }
};
