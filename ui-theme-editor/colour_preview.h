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

// --- Version ------------------------------------------------------------
// colour_preview.h 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: the new and old preview box of the colour picker (D-030)

// The preview box of the colour picker: the top half shows the picked colour, the bottom half the colour the picker
// opened with, both over a checkerboard so a see-through colour shows as see-through. A click on the bottom half asks
// for the old colour back; a colour can be dragged out and dropped in.
class ColourPreview : public QWidget
{
    Q_OBJECT

public:
    ColourPreview(const QColor& old, QWidget* parent = nullptr);

    // Without a signal.
    void setColour(const QColor& colour);
    QColor colour() const { return m_colour; }
    QColor old() const { return m_old; }
    // The inside halves.
    QRect newHalf() const;
    QRect oldHalf() const;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void oldColourAsked();
    void colourDropped(const QColor& colour);

protected:
    bool event(QEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    QColor m_colour;
    QColor m_old;
    QPoint m_pressPlace;
    bool m_pressed = false;
    bool m_dragged = false;
};
