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

#include <QToolButton>

// --- Version ------------------------------------------------------------
// round_button.h 3.1.15

// --- Version history ----------------------------------------------------
// v3.1.15: Initial release: the round (i) of Chrono IP Scanner's tab bar

// A small button drawn as a circle, as Chrono IP Scanner's: nothing until the mouse is on it, then a round backdrop a
// shade off the background (also when reached with the keyboard), deeper while pressed; while it is on (checked), an
// outline of the circle. Its icon stands in the middle of the circle.
class RoundButton : public QToolButton
{
public:
    explicit RoundButton(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void focusInEvent(QFocusEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
};
