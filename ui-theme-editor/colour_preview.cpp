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
#include "colour_preview.h"
#include "editor_colours.h"

#include "colour_grid.h"

#include "chrono/look/program_scale.h"

#include <QApplication>
#include <QHelpEvent>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QToolTip>

// --- Version ------------------------------------------------------------
// colour_preview.cpp 7.0.84

// --- Version history ----------------------------------------------------
// v7.0.84: No colour of the interface in the code (D-077)
// v3.1.41: Initial release: the new and old preview box of the colour picker (D-030)

using chrono::scaledSize;

namespace {

// Light and mid grey squares, so a see-through colour shows as see-through.
void drawCheckerboard(QPainter& painter, const QRect& area)
{
    const int square = scaledSize(8);
    painter.fillRect(area, editorColour("chequer_light"));
    for (int y = 0; y * square < area.height(); ++y) {
        for (int x = 0; x * square < area.width(); ++x) {
            if ((x + y) % 2 == 1)
                painter.fillRect(QRect(area.left() + x * square, area.top() + y * square, square, square)
                                     .intersected(area),
                                 editorColour("chequer_dark"));
        }
    }
}

} // namespace

ColourPreview::ColourPreview(const QColor& old, QWidget* parent)
    : QWidget(parent)
    , m_colour(old)
    , m_old(old)
{
    setAcceptDrops(true);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
}

QSize ColourPreview::sizeHint() const
{
    return {scaledSize(60), scaledSize(60)};
}

QSize ColourPreview::minimumSizeHint() const
{
    return sizeHint();
}

void ColourPreview::setColour(const QColor& colour)
{
    m_colour = colour;
    update();
}

QRect ColourPreview::newHalf() const
{
    const QRect inside = rect().adjusted(1, 1, -1, -1);
    return {inside.topLeft(), QSize(inside.width(), inside.height() / 2)};
}

QRect ColourPreview::oldHalf() const
{
    const QRect inside = rect().adjusted(1, 1, -1, -1);
    const int top = inside.top() + inside.height() / 2;
    return {QPoint(inside.left(), top), QPoint(inside.right(), inside.bottom())};
}

void ColourPreview::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    drawSunkenFrame(painter, rect(), this);
    const QRect inside = rect().adjusted(1, 1, -1, -1);
    drawCheckerboard(painter, inside);
    painter.fillRect(newHalf(), m_colour);
    painter.fillRect(oldHalf(), m_old);
}

bool ColourPreview::event(QEvent* event)
{
    // The tooltip belongs to the bottom half only.
    if (event->type() == QEvent::ToolTip) {
        auto* help = static_cast<QHelpEvent*>(event);
        if (oldHalf().contains(help->pos()))
            QToolTip::showText(help->globalPos(), tr("Click to go back to the old colour"), this, oldHalf());
        else
            QToolTip::hideText();
        return true;
    }
    return QWidget::event(event);
}

void ColourPreview::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton)
        return;
    m_pressed = true;
    m_dragged = false;
    m_pressPlace = event->position().toPoint();
}

void ColourPreview::mouseMoveEvent(QMouseEvent* event)
{
    if (!m_pressed || m_dragged || (event->buttons() & Qt::LeftButton) == 0)
        return;
    if ((event->position().toPoint() - m_pressPlace).manhattanLength() < QApplication::startDragDistance())
        return;
    m_dragged = true;
    dragColour(this, m_colour);
}

void ColourPreview::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton || !m_pressed)
        return;
    m_pressed = false;
    if (!m_dragged && oldHalf().contains(m_pressPlace) && oldHalf().contains(event->position().toPoint()))
        emit oldColourAsked();
}

void ColourPreview::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasColor() && event->source() != this)
        event->acceptProposedAction();
}

void ColourPreview::dropEvent(QDropEvent* event)
{
    if (!event->mimeData()->hasColor())
        return;
    emit colourDropped(qvariant_cast<QColor>(event->mimeData()->colorData()));
    event->acceptProposedAction();
}
