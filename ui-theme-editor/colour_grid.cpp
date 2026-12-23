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
#include "colour_grid.h"

#include "chrono/look/program_scale.h"
#include "chrono/look/window_colours.h"

#include <QApplication>
#include <QDrag>
#include <QKeyEvent>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QStyle>
#include <QStyleOptionFocusRect>

// --- Version ------------------------------------------------------------
// colour_grid.cpp 7.0.84

// --- Version history ----------------------------------------------------
// v7.0.84: No colour of the interface in the code (D-077)
// v3.1.41: Initial release: the basic and custom colours of the colour picker (D-030)

using chrono::ColourRole;
using chrono::scaledSize;

void dragColour(QWidget* source, const QColor& colour)
{
    auto* data = new QMimeData;
    data->setColorData(colour);
    data->setText(colour.name(QColor::HexArgb));
    const int side = scaledSize(30);
    QPixmap image(side, side / 2);
    image.fill(colour);
    QPainter painter(&image);
    painter.setPen(chrono::coloursOf(source).colour(chrono::ColourRole::FieldBorder));
    painter.drawRect(image.rect().adjusted(0, 0, -1, -1));
    painter.end();
    auto* drag = new QDrag(source);
    drag->setMimeData(data);
    drag->setPixmap(image);
    drag->exec(Qt::CopyAction);
}

void drawSunkenFrame(QPainter& painter, const QRect& outside, const QWidget* widget)
{
    // The theme's field border: darker at the top and left, lighter at the bottom and right, so the inside sits lower.
    const QColor border = chrono::coloursOf(widget).colour(ColourRole::FieldBorder);
    const QColor dark = border.darker(130);
    const QColor light = border.lighter(115);
    painter.fillRect(QRect(outside.left(), outside.top(), outside.width(), 1), dark);
    painter.fillRect(QRect(outside.left(), outside.top(), 1, outside.height()), dark);
    painter.fillRect(QRect(outside.left(), outside.bottom(), outside.width(), 1), light);
    painter.fillRect(QRect(outside.right(), outside.top(), 1, outside.height()), light);
}

ColourGrid::ColourGrid(int rows, int columns, std::function<QColor(int)> colourOf, bool takesDrops, QWidget* parent)
    : QWidget(parent)
    , m_rows(rows)
    , m_columns(columns)
    , m_colourOf(std::move(colourOf))
{
    setFocusPolicy(Qt::StrongFocus);
    setAcceptDrops(takesDrops);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

int ColourGrid::cellCount() const
{
    return m_rows * m_columns;
}

QColor ColourGrid::colourOf(int cell) const
{
    return m_colourOf(cell);
}

void ColourGrid::setCurrent(int cell)
{
    m_current = qBound(0, cell, cellCount() - 1);
    update();
}

void ColourGrid::setSelected(int cell)
{
    m_selected = cell;
    update();
}

void ColourGrid::clearSelection()
{
    m_selected = -1;
    update();
}

QSize ColourGrid::cellSize() const
{
    return {scaledSize(28), scaledSize(24)};
}

QSize ColourGrid::sizeHint() const
{
    return {cellSize().width() * m_columns, cellSize().height() * m_rows};
}

QSize ColourGrid::minimumSizeHint() const
{
    return sizeHint();
}

QRect ColourGrid::cellRect(int cell) const
{
    // Column by column: down the first column first.
    const int column = cell / m_rows;
    const int row = cell % m_rows;
    return {QPoint(column * cellSize().width(), row * cellSize().height()), cellSize()};
}

int ColourGrid::cellAt(const QPoint& place) const
{
    if (place.x() < 0 || place.y() < 0)
        return -1;
    const int column = place.x() / cellSize().width();
    const int row = place.y() / cellSize().height();
    if (column >= m_columns || row >= m_rows)
        return -1;
    return column * m_rows + row;
}

void ColourGrid::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    const int margin = scaledSize(3);
    for (int cell = 0; cell < cellCount(); ++cell) {
        const QRect whole = cellRect(cell);
        const QRect frame = whole.adjusted(margin, margin, -margin, -margin);
        drawSunkenFrame(painter, frame, this);
        painter.fillRect(frame.adjusted(1, 1, -1, -1), colourOf(cell));
        if (cell == m_current && hasFocus()) {
            QStyleOptionFocusRect focus;
            focus.initFrom(this);
            focus.rect = whole;
            style()->drawPrimitive(QStyle::PE_FrameFocusRect, &focus, &painter, this);
        }
    }
}

void ColourGrid::choose(int cell)
{
    if (cell < 0 || cell == m_current)
        return;
    setCurrent(cell);
    emit currentChosen(m_current);
}

void ColourGrid::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton)
        return;
    m_pressed = cellAt(event->position().toPoint());
    m_pressPlace = event->position().toPoint();
    m_dragged = false;
    if (m_pressed >= 0) {
        if (m_pressed == m_current)
            emit currentChosen(m_current);
        else
            choose(m_pressed);
    }
}

void ColourGrid::mouseMoveEvent(QMouseEvent* event)
{
    // Further than the drag distance: the pressed cell's colour is dragged.
    if (m_pressed < 0 || m_dragged || (event->buttons() & Qt::LeftButton) == 0)
        return;
    if ((event->position().toPoint() - m_pressPlace).manhattanLength() < QApplication::startDragDistance())
        return;
    m_dragged = true;
    dragColour(this, colourOf(m_pressed));
}

void ColourGrid::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton)
        return;
    const int pressed = m_pressed;
    m_pressed = -1;
    if (pressed >= 0 && !m_dragged) {
        setSelected(m_current);
        emit cellSelected(m_current);
    }
}

void ColourGrid::keyPressEvent(QKeyEvent* event)
{
    const int column = m_current / m_rows;
    const int row = m_current % m_rows;
    // The arrow keys stop at the edges.
    switch (event->key()) {
    case Qt::Key_Left:
        if (column > 0)
            choose(m_current - m_rows);
        break;
    case Qt::Key_Right:
        if (column < m_columns - 1)
            choose(m_current + m_rows);
        break;
    case Qt::Key_Up:
        if (row > 0)
            choose(m_current - 1);
        break;
    case Qt::Key_Down:
        if (row < m_rows - 1)
            choose(m_current + 1);
        break;
    case Qt::Key_Space:
        setSelected(m_current);
        emit cellSelected(m_current);
        break;
    default:
        // Enter and every other key go on to the dialog.
        QWidget::keyPressEvent(event);
        return;
    }
    event->accept();
}

void ColourGrid::focusInEvent(QFocusEvent* event)
{
    update();
    QWidget::focusInEvent(event);
}

void ColourGrid::focusOutEvent(QFocusEvent* event)
{
    update();
    QWidget::focusOutEvent(event);
}

void ColourGrid::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasColor())
        event->acceptProposedAction();
}

void ColourGrid::dragMoveEvent(QDragMoveEvent* event)
{
    if (event->mimeData()->hasColor() && cellAt(event->position().toPoint()) >= 0)
        event->acceptProposedAction();
    else
        event->ignore();
}

void ColourGrid::dropEvent(QDropEvent* event)
{
    const int cell = cellAt(event->position().toPoint());
    if (cell < 0 || !event->mimeData()->hasColor())
        return;
    emit colourDropped(cell, qvariant_cast<QColor>(event->mimeData()->colorData()));
    event->acceptProposedAction();
    update();
}
