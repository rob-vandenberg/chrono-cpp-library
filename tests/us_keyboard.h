// SPDX-License-Identifier: AGPL-3.0-only
//
// The keyboards of the tests, in every Chrono program.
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

#include "chrono/sections_window/c_keyboard_layout.h"

#include <QString>

// --- Version ------------------------------------------------------------
// us_keyboard.h 7.1.113

// --- Version history ----------------------------------------------------
// v7.1.113: Initial release

// Without a screen there is no keyboard layout: a test that presses signs hands one in.
namespace test_keyboards {

inline CKeyboardLayout layoutOf(const QString &plain, const QString &withShift)
{
    CKeyboardLayout layout;
    for (qsizetype place = 0; place < plain.size(); ++place) {
        layout.plain.insert(plain[place].unicode());
        layout.withShift.insert(withShift[place].unicode(), plain[place].unicode());
    }
    return layout;
}

inline CKeyboardLayout us()
{
    return layoutOf(QStringLiteral("`1234567890-=[]\\;',./"), QStringLiteral("~!@#$%^&*()_+{}|:\"<>?"));
}

inline CKeyboardLayout german()
{
    return layoutOf(QStringLiteral("1234567890\u00df+#,.-<"), QStringLiteral("!\"\u00a7$%&/()=?*';:_>"));
}

inline CKeyboardLayout french()
{
    return layoutOf(QStringLiteral("&\u00e9\"'(-\u00e8_\u00e7\u00e0)=$\u00f9*,;:!"), QStringLiteral("1234567890\u00b0+\u00a3%\u00b5?./\u00a7"));
}

inline void use(const CKeyboardLayout &layout)
{
    CKeyboardLayout::useForTests(&layout);
}

} // namespace test_keyboards
