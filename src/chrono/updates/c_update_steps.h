// SPDX-License-Identifier: AGPL-3.0-only
//
// CUpdateSteps, the boxes of the update in every Chrono program.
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

#include "chrono/dialog/c_dialog_box.h"

#include <QObject>
#include <QPointer>

// --- Version ------------------------------------------------------------
// c_update_steps.h 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v5.1.76: CUpdateSteps, a dialog box for each step, in place of the one window CUpdateDialog (D-071)
// v1.1.0: Initial release in the library: the update window of every Chrono program

class CAboutBox;
class CUpdater;
class QWidget;

// **The update's boxes** (cpp-application-requirements.md, section 11.4). It is no box itself: it follows the update, and each
// step has a CDialogBox of its own: "Update available" (Skip This Update; Update, Close), "Downloading update" (Stop),
// "Update downloaded" (Install, Close), "Installing update" (Cancel) and "Update complete" (Restart, Later). The box of
// the next step takes the place of the one before it. A box that was closed doesn't come back by itself; the next offer
// brings it back. It lives as long as the main window.
class CUpdateSteps : public QObject
{
    Q_OBJECT

public:
    CUpdateSteps(CUpdater &updater, QWidget *mainWindow);
    ~CUpdateSteps() override;

    // Every offer of the updater comes forward: asked for by hand at once and modal, with an open About box closed;
    // found by the automatic check only while the main window is on the screen and no other window waits for an answer,
    // without taking the keyboard from someone who is typing.
    void offerWhenFound();
    // The About box's Check for Update asks the updater, and the answer stands beside it.
    void serve(CAboutBox *aboutBox);

    // The box on the screen; null when there is none.
    CDialogBox *box() const { return m_box; }

private:
    void offer(bool byHand);
    void offerWaiting();
    // The update went on to another step, or its words changed.
    void follow();
    // The box of the step the update is in, not shown yet.
    CDialogBox *makeBox();
    // Whether the box closes now that `clicked` was its answer. The next step's own box closes it in its place.
    bool act(const CDialogBox::Button &clicked);
    // Says that the download or the installation was broken off.
    void tell(const QString &title, const QString &text, const QString &name);

    CUpdater &m_updater;
    QWidget *m_mainWindow;
    QPointer<CDialogBox> m_box;
    int m_step = -1;         // the CUpdater::State the box is for
    bool m_waiting = false;  // an offer of the automatic check waits to be shown
};
