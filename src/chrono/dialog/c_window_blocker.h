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
#include <QPointer>

class QDialog;
class QEventLoop;
class QKeySequence;
class QMimeData;
class QWidget;

// --- Version ------------------------------------------------------------
// c_window_blocker.h 7.0.83

// --- Version history ----------------------------------------------------
// v7.0.83: Files with clear names and places (D-076)
// v5.1.80: The print window of Windows is not for ask()
// v5.1.79: New: our own modal, in place of Qt's (D-073)

// Our own modal, without Qt's: while a window that blocks is open, the other windows of the program get no keyboard and
// no mouse, can't be closed, and refuse a drop. They go on repainting, get their timers, and notice a drag. The open window
// itself refuses only what carries a DropAnswer (a tab of a program); text and files go to its fields as always. The same
// code for every system.
//
// CDialogBox and CDialogWindow use it by themselves (CDialog::setBlocking). For another dialog, such as a QFileDialog, call
// CWindowBlocker::ask(&dialog) in place of dialog.exec(). See docs/window-blocker.md.
class CWindowBlocker : public QObject
{
    Q_OBJECT

public:
    // One for the whole program; made at the first call, which comes after the QApplication.
    static CWindowBlocker& instance();

    // Shows `window` and blocks everything behind it until it hides, closes or is deleted. Returns at once.
    static void show(QWidget* window);
    // The same, and waits until it has closed. Its result, as QDialog::exec(), which would make it modal for Qt.
    // Not for QPrintDialog on Windows: that window doesn't open this way, and goes through its own exec().
    static int ask(QDialog* dialog);
    // From now on `window` blocks, whether it is on the screen already or is about to be shown.
    static void begin(QWidget* window);

    // Closes `window` for the program itself, also while another window blocks it. Qt tells a program's own QWidget::close() as
    // the user's, which is refused for a blocked window. It may ask something, in front of the one that blocks.
    static bool close(QWidget* window);
    // Closes what was opened from `window`, the last first; null means everything. False when one of them stays.
    // Deleting or hiding a window needs no such call.
    static bool closeFrom(const QWidget* window);

    // The window that waits for an answer now, in front of every other: one of ours, or one that is modal for Qt. Null when
    // there is none.
    static QWidget* current();
    static bool isBlocked(const QWidget* widget);

signals:
    void dragNoticed(QWidget* window);
    void dropRefused(QWidget* window, const QMimeData* data);
    void closeRefused(QWidget* window);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    CWindowBlocker();

    void add(QWidget* window);
    void release(QObject* window);
    bool closeAllFrom(const QWidget* window);
    QWidget* working() const;
    bool blocks(const QWidget* widget) const;
    void bringBack(QWidget* window);
    void bringWorkingBack() { bringBack(working()); }
    static bool belongsTo(const QWidget* window, const QWidget* owner);
    // The window of the program that an event's receiver stands in; null for what is no part of a window.
    static QWidget* windowOf(QObject* receiver);
    static QWidget* ownerOfShortcut(QObject* receiver);
    void useShortcut(const QKeySequence& key) const;

    struct Open {
        QObject* key;  // also once it is being deleted
        QPointer<QWidget> window;
        QPointer<QWidget> before;  // had the keyboard when it opened
        QPointer<QEventLoop> wait;  // of ask()
    };
    QList<Open>::iterator find(const QObject* window);
    QList<Open> m_open;
    QPointer<QWidget> m_closing;  // by the program itself
    bool m_isReturning = false;  // the keyboard is on its way back
};
