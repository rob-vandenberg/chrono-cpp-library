// SPDX-License-Identifier: AGPL-3.0-only
//
// CSectionKeys, the keys of the windows with sections of every Chrono program.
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

#include "chrono/sections_window/c_section_keys.h"

#include "chrono/sections_window/c_keyboard_layout.h"

#include <QAbstractItemView>
#include <QAbstractSpinBox>
#include <QApplication>
#include <QComboBox>
#include <QKeyEvent>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_section_keys.cpp 7.1.113

// --- Version history ----------------------------------------------------
// v7.1.113: A key with Shift and a sign goes by its key: Ctrl+Shift+8 (D-095)
// v7.1.101: A list or a table on a page keeps PgUp and PgDn
// v1.0.0: Moved into the Chrono C++ library
// v0.2.103: Shortcuts of two keys in a row
// v0.0.36: Initial release

namespace {

constexpr Qt::KeyboardModifiers modifiersOfAKey =
    Qt::ShiftModifier | Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier | Qt::KeypadModifier;

bool isPageKey(int key)
{
    return key == Qt::Key_PageUp || key == Qt::Key_PageDown;
}

} // namespace

CSectionKeys::CSectionKeys(QWidget *window, const QWidget *sidebar)
    : QObject(window)
    , m_window(window)
    , m_sidebar(sidebar)
    , m_pairs(new CKeyPairs(window, CKeyPairs::First::Window))
{
    // Of the whole program, because a key goes to the field with the focus first.
    QApplication::instance()->installEventFilter(this);
}

void CSectionKeys::setKeys(const Keys &keys, const QList<CKeyPairs::Pair> &others)
{
    m_keys = keys;
    QList<CKeyPairs::Pair> pairs = others;
    const auto add = [this, &pairs](const QList<QKeySequence> &all, const std::function<void()> &run) {
        for (const QKeySequence &each : all) {
            if (!CKeyPairs::isPair(each))
                continue;
            const bool isPage = isPageKey(each[0].key()) && (each[0].keyboardModifiers() & ~Qt::KeypadModifier) == 0;
            pairs.append({each, run, [this, isPage] { return !isPage || !keepsPageKeys(QApplication::focusWidget()); }});
        }
    };
    add(keys.search, [this] { emit searchAsked(); });
    add(keys.previous, [this] { emit stepAsked(-1); });
    add(keys.next, [this] { emit stepAsked(1); });
    m_pairs->setPairs(pairs);
}

// A dropdown and a number field use PgUp and PgDn themselves, and so does a list or a table of a page.
bool CSectionKeys::keepsPageKeys(const QWidget *field) const
{
    if (field == nullptr || field == m_sidebar)
        return false;
    return qobject_cast<const QComboBox *>(field) != nullptr || qobject_cast<const QAbstractSpinBox *>(field) != nullptr
        || qobject_cast<const QAbstractItemView *>(field) != nullptr;
}

bool CSectionKeys::isReserved(const QKeySequence &keys)
{
    if (keys.isEmpty())
        return false;
    const QKeySequence key = CKeyPairs::firstOf(keys);  // the second can be any key
    const Qt::KeyboardModifiers modifiers = key[0].keyboardModifiers();
    switch (key[0].key()) {
    case Qt::Key_Escape:
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_Tab:
    case Qt::Key_Backtab:
    case Qt::Key_Space:
    case Qt::Key_Left:
    case Qt::Key_Right:
    case Qt::Key_Up:
    case Qt::Key_Down:
    case Qt::Key_Home:
    case Qt::Key_End:
    case Qt::Key_Delete:
    case Qt::Key_Backspace:
        return true;
    case Qt::Key_F4:
        return (modifiers & ~Qt::KeypadModifier) == 0;  // opens the list of a dropdown
    default:
        break;
    }
    const bool isCharacter = key[0].key() < Qt::Key_Escape;
    if (isCharacter && (modifiers & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier)) == 0)
        return true;
    // What a text field does with a key.
    constexpr QKeySequence::StandardKey editing[] = {
        QKeySequence::Undo, QKeySequence::Redo, QKeySequence::Cut, QKeySequence::Copy, QKeySequence::Paste, QKeySequence::SelectAll,
        QKeySequence::Deselect, QKeySequence::DeleteStartOfWord, QKeySequence::DeleteEndOfWord, QKeySequence::DeleteEndOfLine,
        QKeySequence::DeleteCompleteLine, QKeySequence::MoveToStartOfLine, QKeySequence::MoveToEndOfLine,
        QKeySequence::SelectStartOfLine, QKeySequence::SelectEndOfLine};
    return std::any_of(std::begin(editing), std::end(editing),
                       [&key](QKeySequence::StandardKey each) {
                           const QList<QKeySequence> bindings = QKeySequence::keyBindings(each);
                           return std::any_of(bindings.cbegin(), bindings.cend(), [&key](const QKeySequence &other) { return CKeyPairs::isSamePress(other, key); });
                       });
}

bool CSectionKeys::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() != QEvent::KeyPress)
        return false;
    const auto *field = qobject_cast<QWidget *>(watched);
    if (field == nullptr || field->window() != m_window)
        return false;
    const auto *press = static_cast<QKeyEvent *>(event);
    const Qt::KeyboardModifiers modifiers = press->modifiers() & modifiersOfAKey;
    const bool isPage = isPageKey(press->key());
    if (isPage && (modifiers & ~Qt::KeypadModifier) == 0) {
        if (keepsPageKeys(field))
            return false;
        // At its end a list doesn't take the key, and Qt offers it to what the list stands in: there it stops.
        const QWidget *list = m_window->focusWidget();
        if (qobject_cast<const QAbstractItemView *>(list) != nullptr && list != m_sidebar && field->isAncestorOf(list))
            return true;
    }
    const auto key = static_cast<Qt::Key>(press->key());
    // A sign typed with Shift is also its key: Ctrl+Shift+8.
    const bool isSignWithShift = CKeyboardLayout::isSign(key) && modifiers.testFlag(Qt::ShiftModifier);
    const QList<QKeyCombination> ways = isSignWithShift ? CKeyPairs::waysToWrite(*press) : QList<QKeyCombination>{QKeyCombination(modifiers, key)};
    if (std::any_of(ways.cbegin(), ways.cend(), [this](QKeyCombination each) { return use(QKeySequence(each)); }))
        return true;
    // PgUp and PgDn of the number pad are the same keys.
    return isPage && modifiers.testFlag(Qt::KeypadModifier) && use(QKeySequence(QKeyCombination(modifiers & ~Qt::KeypadModifier, key)));
}

bool CSectionKeys::use(const QKeySequence &key)
{
    if (m_keys.search.contains(key))
        emit searchAsked();
    else if (m_keys.previous.contains(key))
        emit stepAsked(-1);
    else if (m_keys.next.contains(key))
        emit stepAsked(1);
    else
        return false;
    return true;
}
