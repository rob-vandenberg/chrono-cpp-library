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

#include <QColor>
#include <QPoint>
#include <QWidget>

#include <functional>

// --- Version ------------------------------------------------------------
// colour_grid.h 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: the basic and custom colours of the colour picker (D-030)

// A grid of colour cells of the colour picker: the basic colours or the custom colours. The cells are numbered column
// by column. One cell is current (its focus rectangle shows while the grid has the focus) and one may be selected.
class ColourGrid : public QWidget
{
    Q_OBJECT

public:
    // `colourOf` gives the colour of a cell by its number; `takesDrops` lets a colour be dropped on a cell.
    ColourGrid(int rows, int columns, std::function<QColor(int)> colourOf, bool takesDrops, QWidget* parent = nullptr);

    int cellCount() const;
    QColor colourOf(int cell) const;
    int current() const { return m_current; }
    int selected() const { return m_selected; }
    // Without a signal: the picker sets these itself.
    void setCurrent(int cell);
    void setSelected(int cell);
    void clearSelection();
    // The cell at `place`, or -1; and the place of a cell.
    int cellAt(const QPoint& place) const;
    QRect cellRect(int cell) const;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    // A cell made current by a click or the arrow keys.
    void currentChosen(int cell);
    // A cell selected by releasing the mouse on it, or by Space.
    void cellSelected(int cell);
    // A colour dropped on a cell.
    void colourDropped(int cell, const QColor& colour);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void focusInEvent(QFocusEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    QSize cellSize() const;
    void choose(int cell);

    int m_rows;
    int m_columns;
    std::function<QColor(int)> m_colourOf;
    int m_current = 0;
    int m_selected = -1;
    int m_pressed = -1;
    QPoint m_pressPlace;
    bool m_dragged = false;
};

// Starts dragging `colour` from `source`: a small block of the colour with a thin dark outline.
void dragColour(QWidget* source, const QColor& colour);

// A sunken frame around `inside`, in the frame colours of `widget`'s theme.
void drawSunkenFrame(QPainter& painter, const QRect& outside, const QWidget* widget);
