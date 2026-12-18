// SPDX-License-Identifier: AGPL-3.0-only
//
// CUpdateDialog, the update window of every Chrono program.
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
// c_update_dialog.h 1.1.0

// --- Version history ----------------------------------------------------
// v1.1.0: Initial release in the library: the update window of every Chrono program

class CAboutBox;
class CUpdater;
class QDialogButtonBox;
class QLabel;
class QProgressBar;
class QPushButton;

// **The update's window** (application-requirements.md, section 11.4). It follows the update step by step: "Update
// available" (Update, Skip This Update, Close; the download's progress and Stop), "Update downloaded" (Install,
// Close), "Installing update" (Cancel) and, once installed, Restart or Later. It closes by itself when there is
// nothing left to offer. Its size is what it holds at the scale in use, and it stands in the middle of the main
// window, its parent.
class CUpdateDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CUpdateDialog(CUpdater &updater, QWidget *parent = nullptr);

    // Every offer of `updater` comes forward in this window: asked for by hand at once and modal, with an open About
    // box closed; found by the automatic check only while the main window is on the screen and no other window waits
    // for an answer, without taking the keyboard from someone who is typing.
    void offerWhenFound();
    // The About box's Check for Update asks the updater, and the answer stands beside it.
    void serve(CAboutBox *aboutBox);

    // Found by the automatic check: shown without taking the keyboard.
    void showQuietly();

    QPushButton *downloadButton() const { return m_download; }
    QPushButton *skipButton() const { return m_skip; }
    QPushButton *stopButton() const { return m_stop; }
    QPushButton *installButton() const { return m_install; }
    QPushButton *restartButton() const { return m_restart; }
    QPushButton *cancelInstallButton() const { return m_cancelInstall; }
    QPushButton *closeButton() const { return m_close; }
    QLabel *problemLabel() const { return m_problem; }

public slots:
    // Close, Later, Escape or the close button: the offer is put aside; after the install only the window closes,
    // and Check for Update brings it back with Restart. Nothing while it downloads or installs.
    void reject() override;
    // Stop, and Cancel while it installs, each followed by its confirmation.
    void stopTheDownload();
    void cancelTheInstall();

protected:
    void showEvent(QShowEvent *event) override;
    void changeEvent(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    void offer(bool byHand);
    void offerWaiting();
    void showTexts();
    void showState();
    void measureAgain();
    void refit();
    // The offer that came unasked is modal from its first click on.
    void becomeModal();
    void centreOnTheMainWindow();

    CUpdater &m_updater;
    QLabel *m_message;
    QLabel *m_notes;
    QLabel *m_folder;
    QProgressBar *m_progress;
    QLabel *m_problem;
    QDialogButtonBox *m_buttons;
    QPushButton *m_skip;
    QPushButton *m_download;
    QPushButton *m_stop;
    QPushButton *m_install;
    QPushButton *m_restart;
    QPushButton *m_cancelInstall;
    QPushButton *m_close;
    bool m_waiting = false;  // an offer of the automatic check waits to be shown
};
