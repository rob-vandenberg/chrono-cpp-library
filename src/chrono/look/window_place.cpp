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

#include "chrono/look/window_place.h"

#include "chrono/look/window_centring.h"
#include "chrono/look/program_scale.h"

#include <QEvent>
#include <QGuiApplication>
#include <QRegion>
#include <QScreen>
#include <QSettings>
#include <QWidget>
#include <QWindow>

#include <algorithm>

// --- Version ------------------------------------------------------------
// window_place.cpp 7.1.114

// --- Version history ----------------------------------------------------
// v7.1.114: The frame is asked of the window itself: the widget's answer can be from before the title bar
// v7.1.99: A window for a file keeps its size and place with keepPlaceOfDialog()
// v7.0.85: The window is called Preferences (D-079)
// v7.0.83: Files with clear names and places (D-076)
// v5.1.75: openOnMainApplicationWindow(), for a CDialogWindow (D-070)
// v4.0.68: leaveOut(): a width that comes and goes with a page is not kept (D-061)
// v3.1.15: Sized when made, before its parts get their first size, so an open preview panel opens inside the kept size
// v3.1.14: setFirstPlace: where a window opens the first time, in place of the middle of the main window
// v1.0.0: Moved into the Chrono C++ library
// v0.3.127: setPlace: a window of a tab dragged out of another opens where it was let go
// v0.2.81: pause(), for a window that fills the screen for a while
// v0.1.54: A window opens where it was left: its place is given once, before it is on the screen
// v0.0.7: A maximized window keeps its normal size and place, and opens maximized again; copied from Chrono IP Scanner 1.5.148

namespace chrono {

namespace {

constexpr const char* pausedName = "placePaused";
constexpr const char* firstPlaceName = "placeFirst";
constexpr const char* leftOutName = "placeLeftOut";

QSize leftOut(const QWidget* window)
{
    return {window->property(leftOutName).toInt(), 0};
}

// The corner of the frame at which the window is whole on the screens: `where` itself when it is whole there. Its borders beside and under the content don't
// count, because on Windows they can't be seen and stand beside the screen when a window touches its edge. None when it is on no screen at all.
std::optional<QPoint> wholeOnScreens(const QPoint& where, const QRect& content, const QRect& frame)
{
    const QPoint edge(content.left() - frame.left(), 0);
    const QRect seen(where + edge, QSize(content.width(), content.bottom() - frame.top() + 1));
    QRegion room;
    QRect nearest;
    int most = 0;
    for (const QScreen* screen : QGuiApplication::screens()) {
        const QRect available = screen->availableGeometry();
        room += available;
        const QRect common = available.intersected(seen);
        if (const int size = common.width() * common.height(); !common.isEmpty() && size > most) {
            most = size;
            nearest = available;
        }
    }
    if (nearest.isEmpty())
        return std::nullopt;
    if (QRegion(seen).subtracted(room).isEmpty())
        return where;
    // One larger than the screen shows its title bar and its left side.
    return QPoint(std::max(nearest.left(), std::min(where.x(), nearest.right() + 1 - frame.width())),
                  std::max(nearest.top(), std::min(where.y(), nearest.bottom() + 1 - frame.height())));
}

// The window with its title bar and frame. Asked of the window itself: the widget keeps the answer of its last move, and on a busy computer the window
// manager tells the title bar's size later. While it makes the frame, Qt can work out one smaller than the content: not known yet.
QRect frameOf(const QWidget* window)
{
    const QWindow* handle = window->windowHandle();
    const QMargins frame = handle != nullptr ? handle->frameMargins() : QMargins();
    const bool isKnown = frame.left() >= 0 && frame.top() >= 0 && frame.right() >= 0 && frame.bottom() >= 0;
    return isKnown ? window->geometry() + frame : window->geometry();
}

QSize scaled(const QSize& atFullSize)
{
    return {scaledSize(atFullSize.width()), scaledSize(atFullSize.height())};
}

} // namespace

void keepPlaceOfDialog(QWidget* window, QSettings& settings, const QString& key)
{
    auto* place = new WindowPlace(window, settings, key);
    place->openOnMainApplicationWindow();
    place->openWholeOnScreen();
}

void takeOverGeometry(QWidget* window, QSettings& settings, const QString& oldKey, const QString& key)
{
    const QByteArray old = settings.value(oldKey).toByteArray();
    settings.remove(oldKey);
    if (old.isEmpty() || settings.contains(key + QStringLiteral("-size")) || !window->restoreGeometry(old)) {
        return;
    }
    // Kept at the scale in use now: the old value does not say which scale it was taken at.
    settings.setValue(key + QStringLiteral("-size"), QSizeF(window->size()) / (programScale() / 100.0));
    settings.setValue(key + QStringLiteral("-position"), window->pos());
}

QSize frameAround(const QWidget* window)
{
    return frameOf(window).size() - window->geometry().size();
}

WindowPlace::WindowPlace(QWidget* window, QSettings& settings, const QString& key, QSize first, QSize smallest)
    : QObject(window)
    , m_window(window)
    , m_settings(settings)
    , m_key(key)
    , m_first(first)
    , m_smallest(smallest)
{
    window->installEventFilter(this);
    // Its size now, before its layouts first give its parts theirs, so a part that reacts to its first size (a preview
    // panel open at the start) starts from the window's own size; a window given its size is not shrunk to its
    // contents by Qt when it shows.
    if (!window->isVisible())
        fitSize();
}

bool WindowPlace::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_window && event->type() == QEvent::Show && !m_placed) {
        m_placed = true;
        fitSize();
        place();
        // Some desktops tell the title bar's size only once the window is on screen: its size is fitted again then.
        QMetaObject::invokeMethod(this, [this] {
            fitSize();
            if (m_isWhole && m_window->isVisible() && !m_window->isMaximized())
                bringWhole();
        }, Qt::QueuedConnection);
    }
    if (watched == m_window && event->type() == QEvent::Hide && m_placed) {
        if (!m_window->property(pausedName).toBool())
            keep();
    }
    if (watched == m_window && event->type() == QEvent::DynamicPropertyChange && static_cast<const QDynamicPropertyChangeEvent*>(event)->propertyName() == pausedName
        && m_placed && m_window->property(pausedName).toBool())
        keep();
    return QObject::eventFilter(watched, event);
}

void WindowPlace::setFirstPlace(QWidget* window, const QPoint& where)
{
    window->setProperty(firstPlaceName, where);
}

void WindowPlace::pause(QWidget* window, bool isPaused)
{
    window->setProperty(pausedName, isPaused);
}

void WindowPlace::leaveOut(QWidget* window, int width)
{
    window->setProperty(leftOutName, width);
}

void WindowPlace::keep()
{
    // The size at 100%, so that it scales with the program; the place as it is. A maximized window keeps the size
    // and place it had before, and that it was maximized (cpp-application-requirements.md, section 10.5 item 8).
    const double scale = programScale() / 100.0;
    const bool maximized = m_window->isMaximized();
    const QRect normal = maximized ? m_window->normalGeometry() : m_window->geometry();
    m_settings.setValue(m_key + QStringLiteral("-maximized"), maximized);
    if (normal.isValid()) {
        // With an open preview panel's room: at the next start the panel opens inside this size. Not with the room of a panel that
        // follows its page: the window can open on another page, and gets that room again when the page shows.
        m_settings.setValue(m_key + QStringLiteral("-size"), QSizeF(normal.size() - leftOut(m_window)) / scale);
        // move() places the frame's corner: the content's corner less the frame's width and title bar.
        const QPoint frameOffset = m_window->geometry().topLeft() - frameOf(m_window).topLeft();
        m_settings.setValue(m_key + QStringLiteral("-position"), normal.topLeft() - frameOffset);
    }
}

void WindowPlace::fitSize()
{
    const QSize frame = frameAround(m_window);
    // Never larger than the screen it opens on, so its buttons stay in reach; its smallest size neither.
    const QScreen* screen = m_window->screen();
    const QSize room = screen != nullptr ? screen->availableGeometry().size() - frame : QSize(1 << 20, 1 << 20);
    if (m_smallest.isValid()) {
        m_window->setMinimumSize((scaled(m_smallest) - frame).boundedTo(room));
    }
    const QSizeF kept = m_settings.value(m_key + QStringLiteral("-size")).toSizeF();
    if (!kept.isEmpty()) {
        m_window->resize(((kept * (programScale() / 100.0)).toSize() + leftOut(m_window)).boundedTo(room));
    } else if (m_first.isValid()) {
        m_window->resize((scaled(m_first) - frame + leftOut(m_window)).boundedTo(room));
    }
}

void WindowPlace::place()
{
    const QVariant first = m_window->property(firstPlaceName);
    if (!m_wanted.has_value() && !m_settings.contains(m_key + QStringLiteral("-position")) && first.isValid())
        m_wanted = first.toPoint();
    if (m_wanted.has_value()) {
        QPoint where = *m_wanted;
        const QScreen* screen = QGuiApplication::screenAt(where);
        if (screen == nullptr)
            screen = m_window->screen();
        if (screen != nullptr) {
            const QRect room = screen->availableGeometry();
            const QSize size = (m_window->size() + frameAround(m_window)).boundedTo(room.size());
            where.setX(std::clamp(where.x(), room.left(), room.right() + 1 - size.width()));
            where.setY(std::clamp(where.y(), room.top(), room.bottom() + 1 - size.height()));
        }
        moveFrameTo(where);
        return;
    }
    const QPoint kept = m_settings.value(m_key + QStringLiteral("-position")).toPoint();
    const bool isKept = m_settings.contains(m_key + QStringLiteral("-position"));
    const std::optional<QPoint> where = !isKept ? std::nullopt
                                        : m_isWhole ? wholeOnScreens(kept, m_window->geometry(), frameOf(m_window))
                                        : QGuiApplication::screenAt(kept + QPoint(1, 1)) != nullptr ? std::optional(kept)
                                                                                                    : std::nullopt;
    if (where.has_value()) {
        moveFrameTo(*where);
    } else if (m_onMainApplicationWindow) {
        centreOnMainWindow(m_window, mainWindowOf(m_window));
    } else {
        centreOnMainWindow(m_window);
    }
    if (m_settings.value(m_key + QStringLiteral("-maximized")).toBool() && !m_window->isMaximized()) {
        m_window->setWindowState(m_window->windowState() | Qt::WindowMaximized);
    }
}

// Once the size of the title bar is known.
void WindowPlace::bringWhole()
{
    const QRect frame = frameOf(m_window);
    const QPoint now = frame.topLeft();
    if (const std::optional<QPoint> where = wholeOnScreens(now, m_window->geometry(), frame); where.has_value() && *where != now)
        moveFrameTo(*where);
}

// `where` is the corner of the frame. The window exists already here, and move() then places its content until the size of the title bar is known: on X11 it
// would open a title bar higher each time.
void WindowPlace::moveFrameTo(const QPoint& where)
{
    m_window->move(where);
    m_window->windowHandle()->setFramePosition(where);
}

} // namespace chrono
