// SPDX-License-Identifier: AGPL-3.0-only
//
// CKeyCatcher, in which the user presses the new key of a command, in every Chrono program.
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

#include "chrono/sections_window/pages/c_key_catcher.h"

#include "chrono/look/colour_table.h"
#include "chrono/look/window_colours.h"
#include "chrono/sections_window/c_key_pairs.h"
#include "chrono/sections_window/c_window_look.h"

#include <QApplication>
#include <QFrame>
#include <QKeyEvent>
#include <QLabel>
#include <QPalette>
#include <QPushButton>
#include <QVBoxLayout>

#include <algorithm>
#include <utility>

// --- Version ------------------------------------------------------------
// c_key_catcher.cpp 7.1.102

// --- Version history ----------------------------------------------------
// v7.1.102: High contrast and Custom beside Light, Dark and Follow the system
// v5.1.75: The part of a CDialogBox, in place of the window CKeyDialog; 6 between its parts, 24 above the buttons (D-070)
// v4.0.63: Its icons follow the background they stand on (D-055)
// v1.0.0: Moved into the Chrono C++ library
// v0.2.113: What is in the way of the key is bold, and orange or red
// v0.2.103: Initial release

namespace {

constexpr int textWidth = 420;
constexpr int fieldHeight = 44;
constexpr double fieldFont = 1.4;  // times the font of the window

// Of the warning triangle and of the icon of Cancel, as they are on a dark window; on a light one the orange is darker, so that it can be read.
constexpr QRgb orangeOnDark = 0xfff67400;
constexpr QRgb orangeOnLight = 0xffa84f00;
constexpr QRgb redOnDark = 0xffef6f5f;
constexpr QRgb redOnLight = 0xffc0392b;
constexpr int middleLightness = 128;

QLabel *sentence(const QString &text)
{
    auto *label = new QLabel(text);
    label->setTextFormat(Qt::PlainText);
    label->setWordWrap(true);
    return label;
}

} // namespace

CKeyCatcher::CKeyCatcher(CDialogBox &box, const CDialogBox::Button &ok, CKeyQuestion::Judge judge)
    : m_box(box)
    , m_judge(std::move(judge))
    , m_shown(new QLabel)
    , m_problem(sentence(QString()))
    , m_ok(box.pushButton(ok))
{
    m_shown->setObjectName(QStringLiteral("keys"));
    m_problem->setObjectName(QStringLiteral("problem"));
    m_problem->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    QFont bold;
    bold.setBold(true);
    m_problem->setFont(bold);
    m_shown->setTextFormat(Qt::PlainText);
    m_shown->setAlignment(Qt::AlignCenter);
    m_shown->setFrameShape(QFrame::StyledPanel);

    auto *column = new QVBoxLayout(this);
    column->setContentsMargins(0, 0, 0, 0);
    column->addWidget(sentence(box.text()));
    column->addWidget(m_shown);
    column->addWidget(sentence(tr("You can also press two keys in a row.")));
    column->addWidget(m_problem, 1);
    CWindowLook::whenScaled(this, [this, column] {
        column->setSpacing(CDialogBox::scaled(CDialogBox::betweenParts));
        QFont large = font();
        large.setPointSizeF(large.pointSizeF() * fieldFont);
        m_shown->setFont(large);
        m_shown->setMinimumSize(CWindowLook::scaledSize(textWidth), CWindowLook::scaledSize(fieldHeight));
        // As wide as its sentences ask; a problem that comes later only makes it higher.
        setMinimumWidth(0);
        setMinimumWidth(column->sizeHint().width());
        m_problem->setMinimumHeight(0);
        makeRoom();
    });
    m_box.setPart(this);
    showKeys();
    QApplication::instance()->installEventFilter(this);
}

bool CKeyCatcher::eventFilter(QObject *watched, QEvent *event)
{
    const auto *widget = qobject_cast<QWidget *>(watched);
    if (widget == nullptr || widget->window() != &m_box)
        return false;
    if (event->type() == QEvent::ShortcutOverride) {
        event->accept();  // no shortcut of the program runs
        return true;
    }
    if (event->type() != QEvent::KeyPress)
        return false;
    take(*static_cast<QKeyEvent *>(event));
    return true;
}

void CKeyCatcher::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::PaletteChange)
        colourTheProblem();
}

void CKeyCatcher::take(const QKeyEvent &press)
{
    if (press.isAutoRepeat() || !CKeyPairs::isKey(press))
        return;
    if (press.key() == Qt::Key_Escape) {
        m_box.reject();
        return;
    }
    const QKeyCombination key = CKeyPairs::pressed(press);
    const bool isEnter = key.key() == Qt::Key_Return || key.key() == Qt::Key_Enter;
    if (isEnter && (key.keyboardModifiers() & ~Qt::KeypadModifier) == 0 && !m_keys.isEmpty()) {
        m_ok->click();  // does nothing while it is grey
        return;
    }
    m_keys = m_keys.count() == 1 ? QKeySequence(m_keys[0], key) : QKeySequence(key);
    showKeys();
}

void CKeyCatcher::showKeys()
{
    const CKeyQuestion::Obstacle obstacle = m_keys.isEmpty() ? CKeyQuestion::Obstacle() : m_judge(m_keys);
    m_shown->setText(CKeyQuestion::text(m_keys));
    m_problem->setText(CKeyQuestion::withBreaks(CKeyQuestion::text(obstacle, m_keys)));
    m_canBeUsed = obstacle.canBeTakenAway();
    m_ok->setEnabled(!m_keys.isEmpty() && m_canBeUsed);
    colourTheProblem();
    makeRoom();
}

void CKeyCatcher::colourTheProblem()
{
    const chrono::ColourTable &table = chrono::coloursOf(this);
    const bool isDark = palette().color(QPalette::Window).lightness() < middleLightness;
    QColor colour = QColor::fromRgba(m_canBeUsed ? (isDark ? orangeOnDark : orangeOnLight) : (isDark ? redOnDark : redOnLight));
    if (table.isHighContrast())
        colour = m_canBeUsed ? table.base(chrono::BaseColour::Warning) : table.colour(chrono::ColourRole::TextAlarm);
    QPalette colours;
    colours.setColor(QPalette::WindowText, colour);
    m_problem->setPalette(colours);
}

void CKeyCatcher::makeRoom()
{
    // Two lines always: the box stays as it is when a usual problem comes. Long names can need more, and then it stays higher.
    const int usual = 2 * m_problem->fontMetrics().lineSpacing();
    const int width = std::max(m_problem->width(), m_shown->minimumWidth());
    m_problem->setMinimumHeight(std::max({m_problem->minimumHeight(), usual, m_problem->heightForWidth(width)}));
    m_box.refit();
}
