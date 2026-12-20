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
#include "code_name_tip.h"

#include <QApplication>
#include <QClipboard>
#include <QCursor>
#include <QEvent>
#include <QHelpEvent>
#include <QMouseEvent>
#include <QScreen>
#include <QToolTip>

// --- Version ------------------------------------------------------------
// code_name_tip.cpp 3.1.43

// --- Version history ----------------------------------------------------
// v3.1.43: Initial release: the code names of a row as a tooltip that a click copies (D-032)

namespace {

QPointer<CodeNameTip>& theTip()
{
    static QPointer<CodeNameTip> tip;
    return tip;
}

// Watches a row name: the mouse resting on it shows the tip, the mouse leaving it hides the tip.
class NameWatcher : public QObject
{
public:
    NameWatcher(QWidget* name, const QString& codes)
        : QObject(name)
        , m_codes(codes)
    {
        name->installEventFilter(this);
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        auto* name = static_cast<QWidget*>(watched);
        if (event->type() == QEvent::ToolTip) {
            CodeNameTip::showFor(name, m_codes, static_cast<QHelpEvent*>(event)->globalPos());
            return true;
        }
        if (event->type() == QEvent::Leave)
            CodeNameTip::leaveOwner(name);
        return QObject::eventFilter(watched, event);
    }

private:
    QString m_codes;
};

} // namespace

CodeNameTip::CodeNameTip()
    : QLabel(nullptr, Qt::ToolTip | Qt::FramelessWindowHint)
{
    setObjectName(QStringLiteral("codeNameTip"));
    setAttribute(Qt::WA_DeleteOnClose);
    setForegroundRole(QPalette::ToolTipText);
    setBackgroundRole(QPalette::ToolTipBase);
    setAutoFillBackground(true);
    setPalette(QToolTip::palette());
    setFont(QToolTip::font());
    setMargin(4);
    setFrameStyle(QFrame::Box | QFrame::Plain);
}

CodeNameTip* CodeNameTip::shown()
{
    CodeNameTip* tip = theTip();
    return tip != nullptr && tip->isVisible() ? tip : nullptr;
}

void CodeNameTip::showFor(QWidget* owner, const QString& text, const QPoint& globalMouse)
{
    if (theTip() == nullptr)
        theTip() = new CodeNameTip;
    CodeNameTip* tip = theTip();
    // A name that goes, when its section is built anew, takes its tip with it.
    if (tip->m_owner != owner)
        connect(owner, &QObject::destroyed, tip, [tip, owner] {
            if (tip->m_owner == owner)
                tip->close();
        });
    tip->m_owner = owner;
    tip->setText(text);
    tip->adjustSize();
    // Right under the name, touching it, so the mouse reaches the tip without leaving both.
    QPoint place(globalMouse.x(), owner->mapToGlobal(QPoint(0, owner->height() - 1)).y());
    if (const QScreen* screen = owner->screen()) {
        const QRect room = screen->availableGeometry();
        place.setX(std::clamp(place.x(), room.left(), std::max(room.left(), room.right() + 1 - tip->width())));
    }
    tip->move(place);
    tip->show();
    tip->raise();
}

void CodeNameTip::leaveOwner(QWidget* owner)
{
    CodeNameTip* tip = shown();
    if (tip == nullptr || tip->m_owner != owner)
        return;
    if (!tip->geometry().contains(QCursor::pos()))
        tip->close();
}

void CodeNameTip::mousePressEvent(QMouseEvent* event)
{
    // Exactly the text the tip shows.
    QApplication::clipboard()->setText(text());
    event->accept();
    close();
}

void CodeNameTip::leaveEvent(QEvent* event)
{
    QLabel::leaveEvent(event);
    const QWidget* owner = m_owner;
    const bool onOwner = owner != nullptr && owner->isVisible()
                         && owner->rect().contains(owner->mapFromGlobal(QCursor::pos()));
    if (!onOwner)
        close();
}

void giveCodeNameTip(QWidget* name, const QString& codes)
{
    if (!codes.isEmpty())
        new NameWatcher(name, codes);
}
