// SPDX-License-Identifier: AGPL-3.0-only
//
// CKeyCatcher, in which the user presses the new key of a command, in every Chrono program.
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

#include "chrono/sections_window/pages/c_key_question.h"

#include "chrono/dialog/c_dialog_box.h"

#include <QKeySequence>
#include <QWidget>

class QKeyEvent;
class QLabel;
class QPushButton;

// --- Version ------------------------------------------------------------
// c_key_catcher.h 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: The part of a CDialogBox, in place of the window CKeyDialog (D-070)
// v1.0.0: Moved into the Chrono C++ library
// v0.2.113: What is in the way of the key is bold, and orange or red
// v0.2.103: Initial release

// The part of the box "Press the new key" (CKeyQuestion::newKey) between its title and its buttons. It shows the keys as they are pressed: one
// key, or two in a row; a third starts again. Every key counts, also Tab and Space; only Esc cancels, and Enter means OK once a key stands there.
// Nothing is taken without OK. What is in the way of the keys stands out: orange when OK can take the key away, red when the keys can't be used.
class CKeyCatcher : public QWidget
{
    Q_OBJECT

public:
    // `box` gets this part; `ok` is its button OK.
    CKeyCatcher(CDialogBox &box, const CDialogBox::Button &ok, CKeyQuestion::Judge judge);

    QKeySequence keys() const { return m_keys; }

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void changeEvent(QEvent *event) override;

private:
    void take(const QKeyEvent &press);
    void showKeys();
    void colourTheProblem();
    void makeRoom();

    CDialogBox &m_box;
    CKeyQuestion::Judge m_judge;
    QKeySequence m_keys;
    bool m_canBeUsed = true;
    QLabel *m_shown;
    QLabel *m_problem;
    QPushButton *m_ok;
};
