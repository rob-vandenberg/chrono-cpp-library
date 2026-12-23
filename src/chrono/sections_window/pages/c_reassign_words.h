// SPDX-License-Identifier: AGPL-3.0-only
//
// CReassignWords, the words of the question about a key that is in use, in every Chrono program.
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

#include "chrono/sections_window/pages/c_key_question.h"

#include <QKeySequence>
#include <QList>
#include <QString>
#include <QWidget>

class QLabel;
class QScrollArea;

// --- Version ------------------------------------------------------------
// c_reassign_words.h 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: The part of a CDialogBox, in place of the window CReassignQuestion (D-070)
// v1.0.0: Moved into the Chrono C++ library
// v0.2.111: Initial release

// The words of the box that asks (CKeyQuestion::reassign) whether an action gets a key that is in use, and names every action that loses its key
// for it. Each sentence starts on a line of its own, and so does a name that doesn't fit behind the words before it. A long list of names scrolls.
class CReassignWords : public QWidget
{
    Q_OBJECT

public:
    CReassignWords(const QKeySequence &key, const QList<CKeyQuestion::Owner> &owners, const QString &action);

    // Everything it says, with the lines as they are shown.
    QString text() const;

private:
    // A sentence with the place of a name in it, "%1".
    struct Sentence {
        QString words;
        QString name;
    };

    QString lines(const Sentence &sentence, int width) const;
    void layOut();

    Sentence m_has;
    QString m_list;  // the names when there are more, each on its line
    Sentence m_question;
    QLabel *m_hasShown;
    QLabel *m_listShown;
    QScrollArea *m_scroll;
    QLabel *m_questionShown;
};
