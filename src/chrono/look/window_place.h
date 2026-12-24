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

#include <QObject>
#include <QPoint>
#include <QSize>
#include <QString>

#include <optional>

// --- Version ------------------------------------------------------------
// window_place.h 7.1.99

// --- Version history ----------------------------------------------------
// v7.1.99: A window for a file keeps its size and place with keepPlaceOfDialog()
// v7.0.85: The window is called Preferences (D-079)
// v5.1.75: openOnMainApplicationWindow(), for a CDialogWindow (D-070)
// v4.0.68: leaveOut(): a width that comes and goes with a page is not kept (D-061)
// v3.1.15: Sized when made, before its parts get their first size, so an open preview panel opens inside the kept size
// v3.1.14: setFirstPlace: where a window opens the first time, in place of the middle of the main window
// v1.0.0: Moved into the Chrono C++ library
// v0.3.127: setPlace: a window of a tab dragged out of another opens where it was let go
// v0.2.81: pause(), for a window that fills the screen for a while
// v0.1.54: The size and the place apart
// v0.0.7: Copied from Chrono IP Scanner 1.5.148

class QSettings;
class QWidget;

namespace chrono {

// A window keeps its size and position (cpp-application-requirements.md, section 2.3): it opens where it was left; the
// first time at `first` and centred on the main window. `first` and `smallest` are at 100%, the title bar included,
// and scale; an empty one is the window's own.
class WindowPlace : public QObject
{
public:
    WindowPlace(QWidget* window, QSettings& settings, const QString& key, QSize first = {}, QSize smallest = {});

    // The first time it opens in the middle of the main application window, also from another window: a CDialogWindow.
    void openOnMainApplicationWindow() { m_onMainApplicationWindow = true; }
    // A kept place where the window isn't whole on the screens any more, as after another screen, becomes the nearest one where it is.
    void openWholeOnScreen() { m_isWhole = true; }
    // The place of now is kept, and from then on none until the pause ends: for a mode of the window that isn't kept.
    static void pause(QWidget* window, bool isPaused);
    // So many pixels of the window's width come and go with one of its pages (a preview panel), and are not in the size kept (D-061).
    static void leaveOut(QWidget* window, int width);
    // The first time, while no place is kept, the window opens with the frame's corner here, whole on the screen, in
    // place of the middle of the main window. On Wayland the desktop places windows, and this place is not used.
    static void setFirstPlace(QWidget* window, const QPoint& where);
    // This run opens with the frame's corner here, not maximized, and whole on the screen there, in place of the kept place.
    void setPlace(const QPoint& where) { m_wanted = where; }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void fitSize();
    void place();
    void bringWhole();
    void moveFrameTo(const QPoint& where);
    void keep();
    QWidget* m_window;
    QSettings& m_settings;
    QString m_key;
    QSize m_first;
    QSize m_smallest;
    bool m_placed = false;
    bool m_onMainApplicationWindow = false;
    bool m_isWhole = false;
    std::optional<QPoint> m_wanted;
};

// A window for a file, a folder, a color or printing keeps its size and place under `key`, however it is closed. The first time it opens in the middle of the main
// application window, also from another window, and again when its screen is gone; later always whole on the screens. Called when everything else of the window is set up, before it shows:
// Qt gives such a window its size while it is made.
void keepPlaceOfDialog(QWidget* window, QSettings& settings, const QString& key);

// A size and place kept the old way, as Qt's geometry in screen pixels under `oldKey`, becomes the size at 100% and the
// place a WindowPlace with `key` reads; the old value is removed. Nothing happens when there is none.
void takeOverGeometry(QWidget* window, QSettings& settings, const QString& oldKey, const QString& key);

// The size of the title bar and the frame around the window, now that it shows; nothing before.
QSize frameAround(const QWidget* window);

} // namespace chrono
