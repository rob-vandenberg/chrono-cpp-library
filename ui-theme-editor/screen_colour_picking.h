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
#include <QObject>
#include <QPoint>
#include <QPointer>
#include <QWidget>

// --- Version ------------------------------------------------------------
// screen_colour_picking.h 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: Pick Screen Color of the colour picker (D-030)

// The colour on the screen at a point of the desktop, or an invalid colour where the screen cannot be read.
QColor screenColourAt(const QPoint& place);

// Whether this program can read the screen (not on a pure Wayland desktop).
bool canReadScreen();

// Picking a colour from the screen: while it runs the pointer is a cross, every key and click goes to the picking, and
// the colour under the pointer is reported live. Only the pointer is held, never the keyboard (L-9): Esc and Enter
// reach the picker because it keeps the keyboard focus, and switching to another program stays possible.
class ScreenColourPicking : public QObject
{
    Q_OBJECT

public:
    explicit ScreenColourPicking(QObject* parent = nullptr);
    ~ScreenColourPicking() override;

    void start(QWidget* window);
    bool isPicking() const { return !m_window.isNull(); }
    // As if the pointer moved to `place` of the desktop.
    void pointAt(const QPoint& place);

signals:
    // The colour under the pointer at `place`, live.
    void colourUnderPointer(const QColor& colour, const QPoint& place);
    // Picking ended: `taken` is false after Esc.
    void finished(bool taken);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void finish(bool taken);

    QPointer<QWidget> m_window;
};
