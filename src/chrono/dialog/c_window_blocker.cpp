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

#include "chrono/dialog/c_window_blocker.h"
#include "chrono/dialog/title_bar_buttons.h"

#include "chrono/drag_and_drop/drop_answer.h"

#include <QAction>
#include <QApplication>
#include <QCloseEvent>
#include <QDialog>
#include <QDropEvent>
#include <QEventLoop>
#include <QMimeData>
#include <QShortcut>
#include <QShortcutEvent>
#include <QTimer>
#include <QWindow>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_window_blocker.cpp 7.0.83

// --- Version history ----------------------------------------------------
// v7.0.83: A dialog that Qt opens by itself has no minimize button under KWin on X11 either; drop_answer in drag_and_drop
// v6.0.82: A dialog of Qt's own has no minimize button under KWin on X11 either (D-075)
// v5.1.79: New: our own modal, in place of Qt's (D-073)

namespace {

QPointer<CWindowBlocker>& theOne()
{
    static QPointer<CWindowBlocker> one;
    return one;
}

} // namespace

// --- Opening and waiting --------------------------------------------------

CWindowBlocker::CWindowBlocker()
    : QObject(qApp)
{
    qApp->installEventFilter(this);
}

CWindowBlocker& CWindowBlocker::instance()
{
    if (theOne() == nullptr)
        theOne() = new CWindowBlocker;
    return *theOne();
}

void CWindowBlocker::begin(QWidget* window)
{
    instance().add(window);
}

void CWindowBlocker::show(QWidget* window)
{
    begin(window);
    window->show();
    // In front with the keyboard, but never in front of another program that the user works in.
    if (!window->testAttribute(Qt::WA_ShowWithoutActivating) && QGuiApplication::applicationState() == Qt::ApplicationActive) {
        window->raise();
        window->activateWindow();
    }
}

int CWindowBlocker::ask(QDialog* dialog)
{
    // As QDialog::exec(): one that deletes itself when it closes does so once its result is known.
    const QPointer<QDialog> guard(dialog);
    const bool deletesItself = dialog->testAttribute(Qt::WA_DeleteOnClose);
    dialog->setAttribute(Qt::WA_DeleteOnClose, false);
    dialog->setResult(QDialog::Rejected);
    chrono::leaveOutMinimizeButton(dialog);
    QEventLoop wait;
    instance().add(dialog);
    const auto open = instance().find(dialog);
    open->wait = &wait;
    show(dialog);
    if (instance().find(dialog) != instance().m_open.end())
        wait.exec(QEventLoop::DialogExec);
    if (guard == nullptr)
        return QDialog::Rejected;
    const int result = dialog->result();
    if (deletesItself)
        delete dialog;
    return result;
}

void CWindowBlocker::add(QWidget* window)
{
    if (find(window) != m_open.end())
        return;
    // A menu or the list of a dropdown that is open belongs to what is blocked now.
    for (QWidget* popup = QApplication::activePopupWidget(); popup != nullptr;) {
        popup->close();
        QWidget* next = QApplication::activePopupWidget();
        popup = next == popup ? nullptr : next;
    }
    QWidget* active = QApplication::activeWindow();
    m_open.append(Open{window, window, active != window ? active : nullptr, nullptr});
    connect(window, &QObject::destroyed, this, &CWindowBlocker::release);
}

QList<CWindowBlocker::Open>::iterator CWindowBlocker::find(const QObject* window)
{
    return std::find_if(m_open.begin(), m_open.end(), [window](const Open& each) { return each.key == window; });
}

// --- What is open ---------------------------------------------------------

QWidget* CWindowBlocker::current()
{
    QWidget* ours = theOne() != nullptr ? theOne()->working() : nullptr;
    return ours != nullptr ? ours : QApplication::activeModalWidget();
}

bool CWindowBlocker::isBlocked(const QWidget* widget)
{
    return theOne() != nullptr && theOne()->blocks(widget);
}

bool CWindowBlocker::close(QWidget* window)
{
    CWindowBlocker& blocker = instance();
    const QPointer<QWidget> before = blocker.m_closing;
    blocker.m_closing = window;
    const bool isClosed = window->close();
    blocker.m_closing = before;
    return isClosed;
}

bool CWindowBlocker::closeFrom(const QWidget* window)
{
    return theOne() == nullptr || theOne()->closeAllFrom(window);
}

QWidget* CWindowBlocker::working() const
{
    return m_open.isEmpty() ? nullptr : m_open.constLast().window.data();
}

bool CWindowBlocker::blocks(const QWidget* widget) const
{
    const QWidget* top = working();
    if (top == nullptr || widget == nullptr)
        return false;
    for (const QWidget* window = widget->window();; window = window->parentWidget()->window()) {
        if (window == top)
            return false;
        // A menu or tooltip without a parent can only come from the window that works: the others were closed.
        if (window->parentWidget() == nullptr)
            return window->windowType() != Qt::Popup && window->windowType() != Qt::ToolTip;
    }
}

bool CWindowBlocker::belongsTo(const QWidget* window, const QWidget* owner)
{
    while (window != nullptr && window != owner)
        window = window->parentWidget() != nullptr ? window->parentWidget()->window() : nullptr;
    return window != nullptr;
}

bool CWindowBlocker::closeAllFrom(const QWidget* window)
{
    while (QWidget* top = working()) {
        if (top == window || (window != nullptr && !belongsTo(top, window)))
            break;
        const qsizetype before = m_open.size();
        top->close();
        if (m_open.size() >= before)
            return false;
    }
    return true;
}

void CWindowBlocker::release(QObject* window)
{
    const auto found = find(window);
    if (found == m_open.end())
        return;
    const Open closed = *found;
    const bool wasInFront = found + 1 == m_open.end();
    const auto above = m_open.erase(found);
    // The one that was opened from it goes back to where this one would.
    if (above != m_open.end() && (above->before == nullptr || above->before == closed.window))
        above->before = closed.before;
    if (closed.wait != nullptr)
        closed.wait->quit();
    disconnect(window, &QObject::destroyed, this, &CWindowBlocker::release);
    // What was opened from it goes with it.
    if (closed.window != nullptr)
        closeAllFrom(closed.window);
    // The keyboard goes back to where it was, once the closing is over; not when the user is in another program.
    // With two that go at once, the program has no active window any more at the second.
    if (wasInFront && (m_isReturning || QGuiApplication::applicationState() == Qt::ApplicationActive)) {
        m_isReturning = true;
        QTimer::singleShot(0, this, [this, before = closed.before] {
            m_isReturning = false;
            bringBack(before != nullptr && before->isVisible() && !blocks(before) ? before.data() : working());
        });
    }
}

void CWindowBlocker::bringBack(QWidget* window)
{
    if (window != nullptr && window->isVisible() && !window->isActiveWindow()) {
        window->raise();
        window->activateWindow();
    }
}

QWidget* CWindowBlocker::windowOf(QObject* receiver)
{
    if (receiver->isWidgetType())
        return static_cast<QWidget *>(receiver)->window();
    if (!receiver->isWindowType())
        return nullptr;
    QWindow* window = static_cast<QWindow *>(receiver);
    while (window->parent() != nullptr)
        window = window->parent();
    const QWidgetList all = QApplication::topLevelWidgets();
    const auto found = std::find_if(all.begin(), all.end(), [window](const QWidget* each) { return each->windowHandle() == window; });
    return found != all.end() ? *found : nullptr;
}

QWidget* CWindowBlocker::ownerOfShortcut(QObject* receiver)
{
    if (const auto* action = qobject_cast<QAction *>(receiver)) {
        for (QObject* each : action->associatedObjects()) {
            if (each->isWidgetType())
                return static_cast<QWidget *>(each)->window();
        }
    }
    for (QObject* each = receiver; each != nullptr; each = each->parent()) {
        if (each->isWidgetType())
            return static_cast<QWidget *>(each)->window();
    }
    return nullptr;
}

// A blocked window has the same key for the whole program, and Qt found the key ambiguous: the working window's own counts.
void CWindowBlocker::useShortcut(const QKeySequence &key) const
{
    const QWidget* top = working();
    QList<QAction *> actions = top->actions();
    for (const QWidget* each : top->findChildren<QWidget *>()) {
        if (each->window() == top)
            actions += each->actions();
    }
    for (QAction* each : std::as_const(actions)) {
        if (each->isEnabled() && each->shortcuts().contains(key)) {
            each->trigger();
            return;
        }
    }
    for (QShortcut* each : top->findChildren<QShortcut *>()) {
        if (ownerOfShortcut(each) == top && each->isEnabled() && each->keys().contains(key)) {
            emit each->activated();
            return;
        }
    }
}

bool CWindowBlocker::eventFilter(QObject* watched, QEvent* event)
{
    // A dialog that is modal for Qt, such as the properties of a printer, which Qt opens by itself from its print window:
    // the last moment before the desktop gets to see it.
    if (event->type() == QEvent::Polish && watched->isWidgetType() && static_cast<QWidget*>(watched)->isModal()
        && static_cast<QWidget*>(watched)->windowType() == Qt::Dialog)
        chrono::leaveOutMinimizeButton(static_cast<QWidget*>(watched));
    if (m_open.isEmpty())
        return false;
    // The program quits: Qt closes every window, and a blocked one would refuse.
    if (event->type() == QEvent::Quit && watched == qApp) {
        closeAllFrom(nullptr);
        return false;
    }
    switch (event->type()) {
    case QEvent::Show:
        // One that is modal for Qt, such as a CMessageBox or a question of Qt's own file window: it is the one that works.
        if (watched->isWidgetType() && static_cast<QWidget*>(watched)->isWindow() && static_cast<QWidget*>(watched)->isModal()) {
            add(static_cast<QWidget*>(watched));
            if (static_cast<QWidget*>(watched)->testAttribute(Qt::WA_X11NetWmWindowTypeUtility))
                static_cast<QWidget*>(watched)->activateWindow();  // KWin gives such a window the keyboard only when it asks
        }
        return false;

    case QEvent::Hide:
        // Not hidden by the desktop, as with minimizing.
        if (!event->spontaneous() && find(watched) != m_open.end())
            release(watched);
        return false;

    case QEvent::KeyPress:
    case QEvent::KeyRelease:
    case QEvent::ShortcutOverride:
    case QEvent::InputMethod:
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonRelease:
    case QEvent::MouseButtonDblClick:
    case QEvent::NonClientAreaMouseButtonPress:
    case QEvent::NonClientAreaMouseButtonDblClick:
    case QEvent::MouseMove:
    case QEvent::Enter:
    case QEvent::HoverEnter:
    case QEvent::HoverMove:
    case QEvent::Wheel:
    case QEvent::ContextMenu:
    case QEvent::ToolTip:
    case QEvent::WhatsThis:
    case QEvent::TouchBegin:
    case QEvent::TouchUpdate:
    case QEvent::TouchEnd:
    case QEvent::TabletPress:
    case QEvent::TabletMove:
    case QEvent::TabletRelease:
    case QEvent::NativeGesture:
        if (!blocks(windowOf(watched)))
            return false;
        event->ignore();
        if (event->type() == QEvent::MouseButtonPress)
            QTimer::singleShot(0, this, &CWindowBlocker::bringWorkingBack);
        return true;

    case QEvent::Shortcut: {
        auto* shortcut = static_cast<QShortcutEvent *>(event);
        const bool isBehind = blocks(ownerOfShortcut(watched));
        if (!isBehind && !shortcut->isAmbiguous())
            return false;
        useShortcut(shortcut->key());
        return true;
    }

    case QEvent::WindowActivate:
        // The desktop gave the keyboard to a blocked window: back to the one that works.
        if (blocks(windowOf(watched)))
            QTimer::singleShot(0, this, &CWindowBlocker::bringWorkingBack);
        return false;

    case QEvent::Close:
        // Closed by the user, not by the program.
        if (!event->spontaneous() || !blocks(windowOf(watched)) || (m_closing != nullptr && windowOf(watched) == m_closing))
            return false;
        event->ignore();
        emit closeRefused(windowOf(watched));
        QTimer::singleShot(0, this, &CWindowBlocker::bringWorkingBack);
        return true;

    case QEvent::DragEnter:
    case QEvent::DragMove:
    case QEvent::Drop: {
        QWidget* window = windowOf(watched);
        auto* drag = static_cast<QDropEvent *>(event);
        // The one that works takes what it always takes, only never a tab.
        const bool isTabOnWorking = window == working() && chrono::drop_answer::isCarried(drag->mimeData());
        if (window == nullptr || (!blocks(window) && !isTabOnWorking))
            return false;
        if (event->type() == QEvent::DragEnter) {
            chrono::drop_answer::noticed(drag->mimeData());
            emit dragNoticed(window);
        }
        chrono::drop_answer::refuse(drag);
        if (event->type() == QEvent::Drop)
            emit dropRefused(window, drag->mimeData());
        return true;
    }

    case QEvent::DragLeave: {
        const QWidget* window = windowOf(watched);
        if (window == nullptr || (!blocks(window) && window != working()))
            return false;
        chrono::drop_answer::left();
        return blocks(window);
    }

    default:
        return false;
    }
}
