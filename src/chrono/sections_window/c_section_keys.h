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

#pragma once

#include "chrono/sections_window/c_key_pairs.h"

#include <QKeySequence>
#include <QList>
#include <QObject>

class QKeyEvent;
class QWidget;

// --- Version ------------------------------------------------------------
// c_section_keys.h 7.1.101

// --- Version history ----------------------------------------------------
// v7.1.101: A list or a table on a page keeps PgUp and PgDn
// v1.0.0: Moved into the Chrono C++ library
// v0.2.103: Shortcuts of two keys in a row
// v0.0.36: Initial release

// The keys of a window with sections: to the search field, and to the previous and the next section. They work from
// everywhere in the window, also from a field, except that a dropdown, a number field, and a list or table on a page keep
// PgUp and PgDn. A program may let the user change them, also to two keys in a row; none of them may start with a key that isReserved() names.
class CSectionKeys : public QObject
{
    Q_OBJECT

public:
    struct Keys {
        QList<QKeySequence> search{QKeySequence(Qt::Key_F3), QKeySequence(QKeyCombination(Qt::ControlModifier, Qt::Key_F))};
        QList<QKeySequence> previous{QKeySequence(Qt::Key_PageUp)};
        QList<QKeySequence> next{QKeySequence(Qt::Key_PageDown)};
    };

    // Works in `window`, and goes with it. `sidebar`: its list of sections, where PgUp and PgDn go through the sections.
    explicit CSectionKeys(QWidget *window, const QWidget *sidebar = nullptr);

    // `others`: pairs of keys of the program that work in the window too.
    void setKeys(const Keys &keys, const QList<CKeyPairs::Pair> &others = {});
    // Waits for the second key.
    CKeyPairs *pairs() const { return m_pairs; }
    // Whether the window, its fields or typing need the key.
    static bool isReserved(const QKeySequence &key);

signals:
    void searchAsked();
    // -1 to the previous section, 1 to the next.
    void stepAsked(int step);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    bool keepsPageKeys(const QWidget *field) const;
    bool use(const QKeySequence &key);

    QWidget *m_window;
    const QWidget *m_sidebar;
    CKeyPairs *m_pairs;
    Keys m_keys;
};
