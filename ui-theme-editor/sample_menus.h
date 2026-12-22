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

#include <QList>
#include <QObject>
#include <QPoint>
#include <QPointer>

class QAbstractButton;
class QAction;
class QComboBox;
class QKeyEvent;
class QMenu;
class QMouseEvent;
class QWidget;

// --- Version ------------------------------------------------------------
// sample_menus.h 4.0.62

// --- Version history ----------------------------------------------------
// v4.0.62: An Icon button is down only as long as it is pressed (D-054)
// v4.0.61: Initial release: the open menus and dropdown lists of the sample windows stay open (D-053)

// An item of a sample menu that does nothing: a click on it leaves the menu open.
QAction* doesNothing(QAction* item);

// Keeps an open menu or dropdown list of the sample windows open while the person works in the colour editor.
//
// Qt sends every click of the program to an open popup and closes it. Here the menus and the lists are tool windows
// instead, as a menu torn off is: windows of their own, above their sample window, that take no click of another window
// and never the keyboard. What Qt then leaves to the program is done here: one is open at a time; a click elsewhere in a
// sample window, a second click on what opened it and Esc close it; the keys of the sample window go to it; it moves
// along with its window, and comes back with it after minimising.
class SampleMenus : public QObject
{
public:
    explicit SampleMenus(const QList<QWidget*>& samples, QObject* parent = nullptr);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    // The menu or the list that is open: one of the two, and the element of the sample window that opened it.
    struct Open
    {
        QPointer<QMenu> menu;
        QPointer<QComboBox> field;
        QPointer<QWidget> opener;

        bool isOpen() const { return menu != nullptr || field != nullptr; }
    };

    QWidget* sampleOf(const QWidget* widget) const;
    bool isOurs(const QWidget* window) const;
    QMenu* deepestMenu() const;
    QWidget* openWindowAt(const QPoint& globalPlace) const;
    void opened(QWidget* window);
    void closed(const QWidget* window);
    void close();
    void follow();
    void comeBack();
    bool mousePressed(QWidget* widget, QMouseEvent* event);
    bool pressedMenuButton(QWidget* widget, const QMouseEvent* event);
    bool openMenuOf(QAbstractButton* button, Qt::FocusReason reason);
    void releaseIconButton();
    bool draggedInto(QMouseEvent* event);
    bool keyPressed(QKeyEvent* event);

    QList<QPointer<QWidget>> m_samples;
    QList<QPointer<QWidget>> m_windows;
    Open m_open;
    // What was open when its window was minimised, its submenus from the outer to the inner one, and its place.
    Open m_minimised;
    QList<QPointer<QAction>> m_minimisedSubmenus;
    QPoint m_minimisedPlace;
    QPoint m_openerPlace;
    bool m_isFollowing = false;
    bool m_isSendingKey = false;
    // The mouse button went down on what opened it and is still down: it may go up on an item.
    bool m_isDragging = false;
};
