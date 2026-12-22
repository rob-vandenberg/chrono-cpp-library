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

#include "sample_menus.h"

#include "chrono/icon_button/c_icon_button.h"

#include <QAbstractButton>
#include <QAbstractItemView>
#include <QApplication>
#include <QComboBox>
#include <QKeyEvent>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMouseEvent>

#include <algorithm>

// --- Version ------------------------------------------------------------
// sample_menus.cpp 4.0.62

// --- Version history ----------------------------------------------------
// v4.0.62: An Icon button is down only as long as it is pressed (D-054); the space bar opens a menu the same way
// v4.0.61: Initial release: the open menus and dropdown lists of the sample windows stay open (D-053)

namespace {

constexpr const char* doesNothingName = "chronoDoesNothing";

// A window of its own above its sample window, without a frame, that never gets the keyboard.
void makeToolWindow(QWidget* window)
{
    window->setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowDoesNotAcceptFocus);
    window->setAttribute(Qt::WA_ShowWithoutActivating);
}

// Whether choosing `item` leaves its menu open: a line, a disabled item, and one that does nothing in the sample.
bool leavesOpen(const QAction* item)
{
    return item->isSeparator() || !item->isEnabled() || item->property(doesNothingName).toBool();
}

// Whether a click at `place` in `menu` leaves it open: on such an item, or on the edge beside the items.
bool leavesOpen(const QMenu* menu, const QPoint& place)
{
    const QAction* item = menu->actionAt(place);
    return item == nullptr || leavesOpen(item);
}

// Whether `menu` opened from the current item of another menu. Qt also puts the menus of a menu bar in a hidden menu, for a bar
// too narrow for them.
bool isSubmenu(const QMenu* menu)
{
    const QObjectList holders = menu->menuAction()->associatedObjects();
    return std::any_of(holders.begin(), holders.end(), [menu](QObject* holder) {
        const auto* above = qobject_cast<QMenu*>(holder);
        return above != nullptr && above->isVisible() && above->activeAction() == menu->menuAction();
    });
}

// The item of `menu` whose submenu is open.
QAction* openItemOf(const QMenu* menu)
{
    for (QAction* item : menu->actions()) {
        if (item->menu() != nullptr && item->menu()->isVisible())
            return item;
    }
    return nullptr;
}

// Whether the mouse at `place` only passes over `menu`, whose submenu is open: Qt would close that for any other item, also on
// the way out of the menu to the editor. Only an item with a submenu of its own takes its place.
bool passesOver(const QMenu* menu, const QPoint& place)
{
    const QAction* open = openItemOf(menu);
    const QAction* item = menu->actionAt(place);
    return open != nullptr && item != open && (item == nullptr || item->menu() == nullptr);
}

// What opens `menu`: the menu bar or the button that holds it, else the element it was made for.
QWidget* openerOf(const QMenu* menu)
{
    for (QObject* holder : menu->menuAction()->associatedObjects()) {
        if (auto* widget = qobject_cast<QWidget*>(holder); widget != nullptr && qobject_cast<QMenu*>(widget) == nullptr)
            return widget;
    }
    return menu->parentWidget();
}

// The menu of a button that opens it at a click.
QMenu* menuOf(const QAbstractButton* button)
{
    for (const QAction* action : button->actions()) {
        if (action->menu() != nullptr)
            return action->menu();
    }
    return nullptr;
}

// Whether `button` stays down as long as its menu is open.
bool staysDown(const QAbstractButton* button)
{
    return qobject_cast<const CIconButton*>(button) == nullptr;
}

} // namespace

QAction* doesNothing(QAction* item)
{
    item->setProperty(doesNothingName, true);
    return item;
}

SampleMenus::SampleMenus(const QList<QWidget*>& samples, QObject* parent)
    : QObject(parent)
{
    for (QWidget* sample : samples) {
        m_samples.append(sample);
        for (QMenu* menu : sample->findChildren<QMenu*>()) {
            m_windows.append(menu);
            // After a choice Qt closes only menus that are popups.
            connect(menu, &QMenu::triggered, this, [this] { close(); });
        }
        for (const QComboBox* field : sample->findChildren<QComboBox*>())
            m_windows.append(field->view()->window());
    }
    for (const QPointer<QWidget>& window : std::as_const(m_windows))
        makeToolWindow(window);
    qApp->installEventFilter(this);
}

QWidget* SampleMenus::sampleOf(const QWidget* widget) const
{
    // A message box of a sample window belongs to it.
    for (QWidget* window = widget->window(); window != nullptr;
         window = window->parentWidget() != nullptr ? window->parentWidget()->window() : nullptr) {
        if (m_samples.contains(window))
            return window;
    }
    return nullptr;
}

bool SampleMenus::isOurs(const QWidget* window) const
{
    return std::any_of(m_windows.begin(), m_windows.end(), [window](const QPointer<QWidget>& one) { return one == window; });
}

QMenu* SampleMenus::deepestMenu() const
{
    QMenu* menu = m_open.menu;
    while (menu != nullptr) {
        const QAction* open = openItemOf(menu);
        if (open == nullptr)
            break;
        menu = open->menu();
    }
    return menu;
}

QWidget* SampleMenus::openWindowAt(const QPoint& globalPlace) const
{
    // The innermost menu lies on top.
    QWidget* found = nullptr;
    for (const QPointer<QWidget>& window : m_windows) {
        if (window == nullptr || !window->isVisible() || !window->geometry().contains(globalPlace))
            continue;
        if (found == nullptr || window == deepestMenu())
            found = window;
    }
    return found;
}

void SampleMenus::opened(QWidget* window)
{
    auto* menu = qobject_cast<QMenu*>(window);
    if (menu != nullptr && isSubmenu(menu))
        return;
    auto* field = menu == nullptr ? qobject_cast<QComboBox*>(window->parentWidget()) : nullptr;
    if (m_open.isOpen() && (m_open.menu != menu || m_open.field != field))
        close();
    m_minimised = {};
    m_open = {menu, field, menu != nullptr ? openerOf(menu) : field};
    if (m_open.opener != nullptr)
        m_openerPlace = m_open.opener->mapToGlobal(QPoint(0, 0));
}

void SampleMenus::closed(const QWidget* window)
{
    const bool isOpenOne = (m_open.menu != nullptr && m_open.menu == window)
                        || (m_open.field != nullptr && m_open.field->view()->window() == window);
    if (!isOpenOne)
        return;
    if (auto* button = qobject_cast<QAbstractButton*>(m_open.opener.data()))
        button->setDown(false);
    m_open = {};
}

void SampleMenus::close()
{
    // Each gives itself up as it hides (closed).
    m_isDragging = false;
    if (m_open.field != nullptr)
        m_open.field->hidePopup();
    if (m_open.menu != nullptr)
        m_open.menu->hide();
    m_open = {};
}

void SampleMenus::follow()
{
    m_isFollowing = false;
    if (!m_open.isOpen() || m_open.opener == nullptr)
        return;
    const QPoint place = m_open.opener->mapToGlobal(QPoint(0, 0));
    const QPoint way = place - m_openerPlace;
    m_openerPlace = place;
    if (way.isNull())
        return;
    for (const QPointer<QWidget>& window : std::as_const(m_windows)) {
        if (window != nullptr && window->isVisible())
            window->move(window->pos() + way);
    }
}

void SampleMenus::comeBack()
{
    const Open back = m_minimised;
    const QList<QPointer<QAction>> submenus = m_minimisedSubmenus;
    m_minimised = {};
    if (back.field != nullptr) {
        back.field->showPopup();
        return;
    }
    if (back.menu == nullptr)
        return;
    if (auto* bar = qobject_cast<QMenuBar*>(back.opener.data()))
        bar->setActiveAction(back.menu->menuAction());
    else if (back.opener != nullptr)
        back.menu->popup(back.opener->mapToGlobal(m_minimisedPlace));
    if (auto* button = qobject_cast<QAbstractButton*>(back.opener.data()); button != nullptr && staysDown(button))
        button->setDown(true);
    QMenu* menu = back.menu;
    for (const QPointer<QAction>& item : submenus) {
        if (item == nullptr)
            break;
        menu->setActiveAction(item);
        menu = item->menu();
    }
}

bool SampleMenus::mousePressed(QWidget* widget, QMouseEvent* event)
{
    m_isDragging = false;
    if (isOurs(widget->window())) {
        auto* menu = qobject_cast<QMenu*>(widget);
        if (menu == nullptr)
            return false;
        const QPoint place = event->position().toPoint();
        if (leavesOpen(menu, place))
            return true;
        // The item may not be the current one yet: see passesOver.
        menu->setActiveAction(menu->actionAt(place));
        return false;
    }
    if (sampleOf(widget) == nullptr)
        return false;
    if (event->button() == Qt::LeftButton)
        m_isDragging = true;
    if (!m_open.isOpen())
        return pressedMenuButton(widget, event);
    if (const auto* bar = qobject_cast<QMenuBar*>(widget); bar != nullptr && bar == m_open.opener) {
        // The menu bar closes its menu on a second click, and changes to the menu of another item, by itself.
        const QAction* item = bar->actionAt(event->position().toPoint());
        if (item == nullptr || !item->isEnabled() || item->menu() == nullptr)
            close();
        return false;
    }
    // A second click on the field or the button only closes; on the list with the right-click menu it is a click elsewhere.
    const bool isSecond = widget == m_open.opener
                       && (m_open.field != nullptr || m_open.menu->menuAction()->associatedObjects().contains(widget));
    close();
    if (isSecond)
        m_isDragging = false;
    return isSecond || pressedMenuButton(widget, event);
}

// Qt waits inside the click on a button until its menu closes. A menu that stays open would keep it waiting, and the next one
// inside it: so the menu opens from here, with the button down as long as it is open; an Icon button only as long as it is
// pressed (D-054).
bool SampleMenus::pressedMenuButton(QWidget* widget, const QMouseEvent* event)
{
    auto* button = qobject_cast<QAbstractButton*>(widget);
    return button != nullptr && event->button() == Qt::LeftButton && openMenuOf(button, Qt::MouseFocusReason);
}

bool SampleMenus::openMenuOf(QAbstractButton* button, Qt::FocusReason reason)
{
    if (!button->isEnabled())
        return false;
    QMenu* menu = menuOf(button);
    if (menu == nullptr || !isOurs(menu))
        return false;
    button->setFocus(reason);
    menu->popup(button->mapToGlobal(QPoint(0, button->height())));
    button->setDown(true);
    return true;
}

void SampleMenus::releaseIconButton()
{
    if (auto* button = qobject_cast<QAbstractButton*>(m_open.opener.data()); button != nullptr && !staysDown(button))
        button->setDown(false);
}

// The button went down on what opened the menu or the list, and the mouse is now on an item: the item gets the event, as it
// does from a popup.
bool SampleMenus::draggedInto(QMouseEvent* event)
{
    if (!m_isDragging || !m_open.isOpen())
        return false;
    const bool isRelease = event->type() == QEvent::MouseButtonRelease;
    if (isRelease)
        m_isDragging = false;
    const QPoint place = event->globalPosition().toPoint();
    QWidget* window = openWindowAt(place);
    if (window == nullptr)
        return false;
    QWidget* target = window;
    if (m_open.field != nullptr)
        target = m_open.field->view()->viewport();
    if (const auto* menu = qobject_cast<QMenu*>(window); isRelease && menu != nullptr && leavesOpen(menu, menu->mapFromGlobal(place)))
        return false;
    QMouseEvent there(event->type(), target->mapFromGlobal(event->globalPosition()), event->globalPosition(), event->button(),
                      event->buttons(), event->modifiers());
    QCoreApplication::sendEvent(target, &there);
    // What opened it hears of the mouse going up as well.
    return !isRelease;
}

bool SampleMenus::keyPressed(QKeyEvent* event)
{
    if (event->type() == QEvent::ShortcutOverride) {
        // No shortcut of the sample window while a menu is open: the key comes back as a key press.
        event->accept();
        return true;
    }
    if (m_open.field != nullptr && event->key() == Qt::Key_Escape) {
        close();
        return true;
    }
    QWidget* target = m_open.field != nullptr ? static_cast<QWidget*>(m_open.field->view()) : deepestMenu();
    if (auto* menu = qobject_cast<QMenu*>(target)) {
        // The item this key chooses: the current one, or the one with its underlined letter.
        QAction* chosen = nullptr;
        if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Space) {
            chosen = menu->activeAction();
        } else {
            for (QAction* item : menu->actions()) {
                const QKeySequence letter = QKeySequence::mnemonic(item->text());
                if (!letter.isEmpty() && letter[0].key() == event->key())
                    chosen = item;
            }
        }
        if (chosen != nullptr && leavesOpen(chosen)) {
            if (chosen->isEnabled())
                menu->setActiveAction(chosen);
            return true;
        }
    }
    m_isSendingKey = true;
    QKeyEvent there(event->type(), event->key(), event->modifiers(), event->text(), event->isAutoRepeat());
    QCoreApplication::sendEvent(target, &there);
    m_isSendingKey = false;
    return true;
}

bool SampleMenus::eventFilter(QObject* watched, QEvent* event)
{
    if (!watched->isWidgetType())
        return false;
    auto* widget = static_cast<QWidget*>(watched);
    switch (event->type()) {
    case QEvent::Show:
        if (isOurs(widget))
            opened(widget);
        break;
    case QEvent::Hide:
        if (isOurs(widget))
            closed(widget);
        else if (m_open.opener == widget && !widget->window()->isMinimized())
            close();
        break;
    case QEvent::WindowStateChange:
        if (!m_samples.contains(widget))
            break;
        if (!widget->isMinimized() && m_minimised.isOpen())
            QMetaObject::invokeMethod(this, &SampleMenus::comeBack, Qt::QueuedConnection);
        if (widget->isMinimized() && m_open.isOpen() && sampleOf(m_open.opener) == widget) {
            const Open open = m_open;
            m_minimisedSubmenus.clear();
            if (open.menu != nullptr) {
                m_minimisedPlace = open.opener->mapFromGlobal(open.menu->pos());
                for (QMenu* menu = deepestMenu(); menu != open.menu; menu = qobject_cast<QMenu*>(menu->parentWidget()))
                    m_minimisedSubmenus.prepend(menu->menuAction());
            }
            close();
            m_minimised = open;
        }
        break;
    case QEvent::Move:
    case QEvent::Resize:
        // The place is known after the window has laid out its elements.
        if (m_open.isOpen() && !m_isFollowing && !isOurs(widget) && sampleOf(widget) != nullptr) {
            m_isFollowing = true;
            QMetaObject::invokeMethod(this, &SampleMenus::follow, Qt::QueuedConnection);
        }
        break;
    case QEvent::Leave:
        // A menu the mouse leaves closes its submenu a moment later. Here the mouse leaves for the editor, and both stay.
        if (const auto* menu = qobject_cast<QMenu*>(widget); menu != nullptr && isOurs(menu))
            return openItemOf(menu) != nullptr;
        break;
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonDblClick:
        return mousePressed(widget, static_cast<QMouseEvent*>(event));
    case QEvent::KeyRelease:
        releaseIconButton();
        break;
    case QEvent::MouseMove:
    case QEvent::MouseButtonRelease: {
        if (event->type() == QEvent::MouseButtonRelease)
            releaseIconButton();
        auto* mouse = static_cast<QMouseEvent*>(event);
        if (!isOurs(widget->window()))
            return sampleOf(widget) != nullptr && draggedInto(mouse);
        const auto* menu = qobject_cast<QMenu*>(widget);
        if (menu == nullptr)
            return false;
        const QPoint place = mouse->position().toPoint();
        return event->type() == QEvent::MouseMove ? passesOver(menu, place) : leavesOpen(menu, place);
    }
    case QEvent::ShortcutOverride:
    case QEvent::KeyPress:
        if (m_open.isOpen() && !m_isSendingKey && !isOurs(widget->window()) && sampleOf(widget) != nullptr)
            return keyPressed(static_cast<QKeyEvent*>(event));
        if (auto* button = qobject_cast<QAbstractButton*>(widget); button != nullptr && !m_open.isOpen() && event->type() == QEvent::KeyPress
            && static_cast<QKeyEvent*>(event)->key() == Qt::Key_Space)
            return openMenuOf(button, Qt::OtherFocusReason);
        break;
    default:
        break;
    }
    return false;
}
