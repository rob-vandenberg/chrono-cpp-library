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


#include "round_button.h"

#include "chrono/look/window_colours.h"

#include <QPainter>

#include <algorithm>

// --- Version ------------------------------------------------------------
// round_button.cpp 3.1.26

// --- Version history ----------------------------------------------------
// v3.1.26: The circle's background and border are the CircleBackground and CircleBorder colours; no percentages
// v3.1.15: Initial release: the round (i) of Chrono IP Scanner's tab bar

RoundButton::RoundButton(QWidget* parent)
    : QToolButton(parent)
{
    setAutoRaise(true);
    setAttribute(Qt::WA_Hover);
}

void RoundButton::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const int side = std::min(width(), height());
    const QRectF circle(QPointF((width() - side) / 2.0, (height() - side) / 2.0), QSizeF(side, side));
    const bool hovered = underMouse() && isEnabled();
    // Focus reached with the keyboard shows as the mouse does, so a person who tabs here sees where they are.
    const bool focused = hasFocus() && window()->testAttribute(Qt::WA_KeyboardFocusChange);
    if (hovered || focused || isDown()) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(chrono::coloursOf(this).colour(chrono::ColourRole::CircleBackground));
        painter.drawEllipse(circle.adjusted(0.5, 0.5, -0.5, -0.5));
    }
    if (isChecked()) {
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(chrono::coloursOf(this).colour(chrono::ColourRole::CircleBorder), std::max(1.0, side / 18.0)));
        painter.drawEllipse(circle.adjusted(1, 1, -1, -1));
    }
    const QSize size = iconSize();
    const QRect place(QPoint((width() - size.width()) / 2, (height() - size.height()) / 2), size);
    icon().paint(&painter, place, Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
}

void RoundButton::focusInEvent(QFocusEvent* event)
{
    QToolButton::focusInEvent(event);
    update();
}

void RoundButton::focusOutEvent(QFocusEvent* event)
{
    QToolButton::focusOutEvent(event);
    update();
}

void RoundButton::enterEvent(QEnterEvent* event)
{
    QToolButton::enterEvent(event);
    update();
}

void RoundButton::leaveEvent(QEvent* event)
{
    QToolButton::leaveEvent(event);
    update();
}
