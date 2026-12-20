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

#include <QLabel>
#include <QPointer>

// --- Version ------------------------------------------------------------
// code_name_tip.h 3.1.43

// --- Version history ----------------------------------------------------
// v3.1.43: Initial release: the code names of a row as a tooltip that a click copies (D-032)

// A tooltip that can be clicked: it shows a row's code names under the row's name, and a click on it puts exactly that
// text on the clipboard. It goes away when the mouse leaves both the name and the tip, or after the click.
class CodeNameTip : public QLabel
{
    Q_OBJECT

public:
    // Shows `text` for `owner`, the name the mouse rests on, right under it at the mouse's x.
    static void showFor(QWidget* owner, const QString& text, const QPoint& globalMouse);
    // Hides it, unless the mouse is on it.
    static void leaveOwner(QWidget* owner);
    // The tip on screen, or null.
    static CodeNameTip* shown();

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    CodeNameTip();

    QPointer<QWidget> m_owner;
};

// A row name that shows `codes` in a CodeNameTip while the mouse rests on it; no tip when `codes` is empty.
void giveCodeNameTip(QWidget* name, const QString& codes);
