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
#include "screen_colour_picking.h"

#include <QApplication>
#include <QCursor>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPixmap>
#include <QScreen>

// --- Version ------------------------------------------------------------
// screen_colour_picking.cpp 3.1.41

// --- Version history ----------------------------------------------------
// v3.1.41: Initial release: Pick Screen Color of the colour picker (D-030)

QColor screenColourAt(const QPoint& place)
{
    QScreen* screen = QGuiApplication::screenAt(place);
    if (screen == nullptr)
        screen = QGuiApplication::primaryScreen();
    if (screen == nullptr)
        return {};
    const QPoint onScreen = place - screen->geometry().topLeft();
    const QPixmap pixel = screen->grabWindow(0, onScreen.x(), onScreen.y(), 1, 1);
    if (pixel.isNull())
        return {};
    return pixel.toImage().pixelColor(0, 0);
}

bool canReadScreen()
{
    return screenColourAt(QCursor::pos()).isValid();
}

ScreenColourPicking::ScreenColourPicking(QObject* parent)
    : QObject(parent)
{
}

ScreenColourPicking::~ScreenColourPicking()
{
    if (m_window)
        m_window->releaseMouse();
}

void ScreenColourPicking::start(QWidget* window)
{
    if (isPicking())
        return;
    m_window = window;
    m_window->grabMouse(Qt::CrossCursor);
    qApp->installEventFilter(this);
    connect(qApp, &QGuiApplication::applicationStateChanged, this, [this](Qt::ApplicationState state) {
        // Switching to another program keeps the colour shown at that moment.
        if (state != Qt::ApplicationActive && isPicking())
            finish(true);
    });
    pointAt(QCursor::pos());
}

void ScreenColourPicking::pointAt(const QPoint& place)
{
    const QColor colour = screenColourAt(place);
    if (colour.isValid())
        emit colourUnderPointer(colour, place);
}

void ScreenColourPicking::finish(bool taken)
{
    qApp->removeEventFilter(this);
    disconnect(qApp, &QGuiApplication::applicationStateChanged, this, nullptr);
    if (m_window)
        m_window->releaseMouse();
    m_window = nullptr;
    emit finished(taken);
}

bool ScreenColourPicking::eventFilter(QObject* watched, QEvent* event)
{
    if (!isPicking())
        return QObject::eventFilter(watched, event);
    switch (event->type()) {
    case QEvent::MouseMove:
        pointAt(static_cast<QMouseEvent*>(event)->globalPosition().toPoint());
        return true;
    case QEvent::MouseButtonRelease:
        pointAt(static_cast<QMouseEvent*>(event)->globalPosition().toPoint());
        finish(true);
        return true;
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonDblClick:
    case QEvent::Wheel:
    case QEvent::KeyRelease:
    case QEvent::Shortcut:
        return true;
    case QEvent::ShortcutOverride:
        // Taken, so no shortcut fires: the key comes as a key press, to the picking.
        event->accept();
        return true;
    case QEvent::KeyPress: {
        const int key = static_cast<QKeyEvent*>(event)->key();
        if (key == Qt::Key_Escape) {
            finish(false);
        } else if (key == Qt::Key_Return || key == Qt::Key_Enter) {
            pointAt(QCursor::pos());
            finish(true);
        }
        return true;
    }
    default:
        return QObject::eventFilter(watched, event);
    }
}
