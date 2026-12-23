// SPDX-License-Identifier: AGPL-3.0-only
//
// CKeyQuestion, which asks for a new key in the Preferences window of every Chrono program.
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

#include "chrono/sections_window/pages/c_key_question.h"

#include "chrono/dialog/c_dialog_box.h"
#include "chrono/sections_window/c_key_pairs.h"
#include "chrono/sections_window/c_window_look.h"
#include "chrono/sections_window/pages/c_key_catcher.h"
#include "chrono/sections_window/pages/c_reassign_words.h"

#include <QCoreApplication>
#include <QPushButton>

// --- Version ------------------------------------------------------------
// c_key_question.cpp 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v5.1.75: Both questions are a CDialogBox (D-070)
// v1.0.0: Moved into the Chrono C++ library
// v0.2.120: A key of the number pad has one name, as Ctrl+Num+ and Ctrl+Num1
// v0.2.113: withBreaks(), so that a long word can go on at the next line
// v0.2.111: A key in use can always be re-assigned, with one question that names every action that loses its key
// v0.2.103: The new key stands in a window with OK, and can be two keys in a row; what is in the way of it
// v0.2.97: A program names the messages as its window
// v0.0.31: Initial release

namespace {

QString tr(const char *text)
{
    return QCoreApplication::translate("CKeyQuestion", text);
}

constexpr qsizetype mostNames = 3;
constexpr qsizetype longestWord = 30;

// The icons these two buttons have in every style.
void giveIcons(const CDialogBox &box, const CDialogBox::Button &ok, const CDialogBox::Button &cancel)
{
    box.pushButton(ok)->setIcon(CWindowLook::iconOn(box.pushButton(ok), QStringLiteral("ok")));
    box.pushButton(cancel)->setIcon(CWindowLook::iconOn(box.pushButton(cancel), QStringLiteral("cancel")));
}

} // namespace

QKeySequence CKeyQuestion::newKey(QWidget *parent, const QString &action, const Judge &judge)
{
    const CDialogBox::Button ok(CKeyCatcher::tr("OK"));
    const CDialogBox::Button cancel(CKeyCatcher::tr("Cancel"));
    CDialogBox box(CKeyCatcher::tr("Press the new key"), CKeyCatcher::tr("Press a key for \"%1\"").arg(action), CDialogBox::Type::Generic, {ok, cancel}, parent);
    box.setTextVisible(false);  // the part shows it
    giveIcons(box, ok, cancel);
    // Every key goes to the new shortcut, so none walks over the buttons.
    for (const CDialogBox::Button &each : box.buttons())
        box.pushButton(each)->setFocusPolicy(Qt::NoFocus);
    box.setDefaultButton(ok);
    box.setEscapeButton(cancel);
    const auto *catcher = new CKeyCatcher(box, ok, judge);
    return box.ask() == ok ? catcher->keys() : QKeySequence();
}

bool CKeyQuestion::reassign(QWidget *parent, const QKeySequence &key, const QList<Owner> &owners, const QString &action, const QString &title)
{
    const CDialogBox::Button ok(CReassignWords::tr("OK"));
    const CDialogBox::Button cancel(CReassignWords::tr("Cancel"));
    auto *words = new CReassignWords(key, owners, action);
    CDialogBox box(title.isEmpty() ? tr("Keyboard shortcuts") : title, words->text(), CDialogBox::Type::Warning, {ok, cancel}, parent);
    box.setTextVisible(false);  // the part shows it
    box.setPart(words);
    giveIcons(box, ok, cancel);
    box.setDefaultButton(cancel);
    box.setEscapeButton(cancel);
    return box.ask() == ok;
}

QString CKeyQuestion::withBreaks(const QString &text)
{
    QString shown;
    qsizetype inWord = 0;
    for (const QChar each : text) {
        inWord = each.isSpace() ? 0 : inWord + 1;
        if (inWord > longestWord && !each.isLowSurrogate() && !each.isMark())
            shown.append(breakHere);
        shown.append(each);
    }
    return shown;
}

QString CKeyQuestion::text(const QKeySequence &key)
{
    QStringList keys;
    for (int place = 0; place < key.count(); ++place) {
        const QKeyCombination each = key[place];
        if (!CKeyPairs::isNumberPadKey(each)) {
            keys.append(QKeySequence(each).toString(QKeySequence::NativeText));
            continue;
        }
        const QString withHeld = QKeySequence(QKeyCombination(each.keyboardModifiers() & ~Qt::KeypadModifier, each.key())).toString(QKeySequence::NativeText);
        const QString alone = QKeySequence(each.key()).toString(QKeySequence::NativeText);
        keys.append(withHeld.chopped(alone.size()) + QStringLiteral("Num") + alone);
    }
    return keys.join(QStringLiteral(", "));
}

QString CKeyQuestion::text(const Obstacle &obstacle, const QKeySequence &key)
{
    const QString first = text(CKeyPairs::firstOf(key));
    QStringList quoted;
    for (const QString &name : obstacle.names)
        quoted.append(QStringLiteral("\"%1\"").arg(name));
    const QString names = quoted.join(QStringLiteral(", "));
    switch (obstacle.kind) {
    case Obstacle::Kind::None:
        break;
    case Obstacle::Kind::Taken:
        return tr("%1 is already used by %2.").arg(text(key), names);
    case Obstacle::Kind::Own:
        return tr("%1 is already a key of this command.").arg(text(key));
    case Obstacle::Kind::Reserved:
        return tr("The %1 key is reserved and cannot be assigned.").arg(first);
    case Obstacle::Kind::FirstTaken:
        return tr("%1 is already used by %2.").arg(first, names);
    case Obstacle::Kind::StartsPairs: {
        QStringList shown = obstacle.names.mid(0, mostNames);
        QString all = shown.join(QStringLiteral("; "));
        if (obstacle.names.size() > mostNames)
            all = tr("%1 and %2 more").arg(all).arg(obstacle.names.size() - mostNames);
        return tr("%1 is the first key of %2.").arg(first, all);
    }
    }
    return {};
}
