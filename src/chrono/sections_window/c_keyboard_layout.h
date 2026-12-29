// SPDX-License-Identifier: AGPL-3.0-only
//
// The signs of the keyboard layout in use, for shortcuts with Shift and a sign, in every Chrono program.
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

#include <QHash>
#include <QKeyCombination>
#include <QSet>

#include <functional>

class QKeyEvent;
class QObject;

// --- Version ------------------------------------------------------------
// c_keyboard_layout.h 7.1.113

// --- Version history ----------------------------------------------------
// v7.1.113: Initial release

// The signs of the keyboard layout in use: which key gives "*" with Shift. Qt tells of a key pressed with Shift by its sign, but runs a
// shortcut with Shift only by the key itself: Ctrl+Shift+8, never Ctrl+Shift+*.
struct CKeyboardLayout
{
    QSet<int> plain;           // what the keys give without Shift
    QHash<int, int> withShift; // a sign that needs Shift, and its key

    static CKeyboardLayout inUse();
    // On Wayland a program hears of its keyboard only after its start, before its first window gets the keyboard.
    bool isKnown() const { return !plain.isEmpty(); }
    // Calls `run` once, as soon as a layout that isn't known yet is known; never when it is known already. Goes with `context`.
    static void whenKnown(QObject *context, const std::function<void()> &run);
    // In place of the layout in use, for tests; nothing gives that one back.
    static void useForTests(const CKeyboardLayout *layout);

    // A digit or a sign, not a letter and not a key with a name.
    static bool isSign(int key);
    // The key by its name without Shift: Ctrl+* and Ctrl+Shift+* become Ctrl+Shift+8. Any other key, and one that isn't found, stays.
    QKeyCombination keyOf(QKeyCombination key) const;
    // The same of a key that is pressed; one that isn't found loses its Shift, because Qt runs the sign alone.
    static QKeyCombination keyOf(const QKeyEvent &press, QKeyCombination key);
};
