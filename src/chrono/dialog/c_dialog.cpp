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

#include "chrono/dialog/c_dialog.h"

#include "chrono/dialog/c_window_blocker.h"
#include "chrono/dialog/title_bar_buttons.h"
#include "chrono/look/window_centring.h"
#include "chrono/look/program_scale.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QPushButton>
#include <QStyle>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_dialog.cpp 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: A predefined button with the program's own words keeps its icon (D-080)
// v7.0.83: Files with clear names and places (D-076)
// v6.0.82: No minimize button under KWin on X11 either (D-075)
// v5.1.79: Our own modal (setBlocking); the row of buttons, for CDialogBox and CDialogWindow alike (D-073)
// v5.1.75: New: what dialog boxes and windows share (D-070)

namespace {

// The icon Qt gives a predefined button. Discard has none, as in the questions of CMessageBox::discard.
QStyle::StandardPixmap pictureOf(CDialog::StandardButton button)
{
    switch (button) {
    case CDialog::Ok: return QStyle::SP_DialogOkButton;
    case CDialog::Save: return QStyle::SP_DialogSaveButton;
    case CDialog::SaveAll: return QStyle::SP_DialogSaveAllButton;
    case CDialog::Open: return QStyle::SP_DialogOpenButton;
    case CDialog::Yes: return QStyle::SP_DialogYesButton;
    case CDialog::YesToAll: return QStyle::SP_DialogYesToAllButton;
    case CDialog::No: return QStyle::SP_DialogNoButton;
    case CDialog::NoToAll: return QStyle::SP_DialogNoToAllButton;
    case CDialog::Abort: return QStyle::SP_DialogAbortButton;
    case CDialog::Retry: return QStyle::SP_DialogRetryButton;
    case CDialog::Ignore: return QStyle::SP_DialogIgnoreButton;
    case CDialog::Close: return QStyle::SP_DialogCloseButton;
    case CDialog::Cancel: return QStyle::SP_DialogCancelButton;
    case CDialog::Help: return QStyle::SP_DialogHelpButton;
    case CDialog::Apply: return QStyle::SP_DialogApplyButton;
    case CDialog::Reset: return QStyle::SP_DialogResetButton;
    case CDialog::RestoreDefaults: return QStyle::SP_RestoreDefaultsButton;
    case CDialog::Discard:
    case CDialog::NoButton: break;
    }
    return QStyle::SP_CustomBase;
}

} // namespace

CDialog::CDialog(QWidget* parent)
    : QDialog(parent)
{
    chrono::leaveOutMinimizeButton(this);
}

int CDialog::scaled(int pixelsAtFullSize)
{
    return chrono::scaledSize(pixelsAtFullSize);
}

QWidget* CDialog::mainWindow() const
{
    return chrono::mainWindowOf(this);
}

// --- Our own modal --------------------------------------------------------

void CDialog::setBlocking(bool isBlocking)
{
    m_isBlocking = isBlocking;
    if (isBlocking && isVisible())
        CWindowBlocker::begin(this);
}

int CDialog::exec()
{
    setBlocking(true);
    return CWindowBlocker::ask(this);
}

void CDialog::open()
{
    setBlocking(true);
    CWindowBlocker::show(this);
}

void CDialog::setVisible(bool isVisible)
{
    // Before it is on the screen, so that nothing behind it gets a key in between.
    if (isVisible && m_isBlocking)
        CWindowBlocker::begin(this);
    const bool opens = isVisible && !this->isVisible();
    QDialog::setVisible(isVisible);
    // KWin gives a window of the type "utility" the keyboard only when it asks for it.
    if (opens && testAttribute(Qt::WA_X11NetWmWindowTypeUtility) && !testAttribute(Qt::WA_ShowWithoutActivating))
        activateWindow();
}

// --- Buttons --------------------------------------------------------------

QWidget* CDialog::makeButtonRow(const Buttons& buttons)
{
    m_row = new QWidget(this);
    m_inRow = new QHBoxLayout(m_row);
    m_inRow->setContentsMargins(0, 0, 0, 0);
    for (const Button& each : buttons.left)
        addButton(each);
    m_inRow->addStretch(1);
    for (const Button& each : buttons.right)
        addButton(each);
    return m_row;
}

void CDialog::press(const Button& button)
{
    m_clicked = button;
    emit buttonClicked(button);
}

void CDialog::changeEvent(QEvent* event)
{
    if (event->type() == QEvent::StyleChange || event->type() == QEvent::LanguageChange) {
        for (const Shown& each : std::as_const(m_shown)) {
            if (each.button.standard() != NoButton)
                dress(each.widget, each.button);
        }
    }
    QDialog::changeEvent(event);
}

void CDialog::addButton(const Button& button)
{
    auto* widget = new QPushButton(button.words(), m_row);
    if (button.standard() != NoButton)
        dress(widget, button);
    connect(widget, &QPushButton::clicked, this, [this, button] { press(button); });
    m_inRow->addWidget(widget);
    m_shown.append({button, widget});
}

void CDialog::dress(QPushButton* widget, const Button& button)
{
    if (button.words().isEmpty()) {
        const QDialogButtonBox wordsOf{QDialogButtonBox::StandardButton(button.standard())};
        if (!wordsOf.buttons().isEmpty())
            widget->setText(wordsOf.buttons().constFirst()->text());
    }
    const QStyle::StandardPixmap picture = pictureOf(button.standard());
    const bool hasIcon = picture != QStyle::SP_CustomBase
                         && widget->style()->styleHint(QStyle::SH_DialogButtonBox_ButtonsHaveIcons, nullptr, widget) != 0;
    widget->setIcon(hasIcon ? widget->style()->standardIcon(picture, nullptr, widget) : QIcon());
}

QDialogButtonBox::ButtonRole CDialog::roleOf(const Button& button)
{
    if (button.standard() == NoButton)
        return QDialogButtonBox::InvalidRole;
    const QDialogButtonBox one{QDialogButtonBox::StandardButton(button.standard())};
    return one.buttons().isEmpty() ? QDialogButtonBox::InvalidRole : one.buttonRole(one.buttons().constFirst());
}

QList<CDialog::Button> CDialog::buttons() const
{
    QList<Button> all;
    for (const Shown& each : m_shown)
        all.append(each.button);
    return all;
}

QPushButton* CDialog::pushButton(const Button& button) const
{
    const auto found = std::find_if(m_shown.cbegin(), m_shown.cend(), [&button](const Shown& each) { return each.button == button; });
    return found == m_shown.cend() ? nullptr : found->widget;
}

void CDialog::setDefaultButton(const Button& button)
{
    QPushButton* widget = pushButton(button);
    if (widget == nullptr)
        return;
    m_default = button;
    widget->setDefault(true);
    if (widget->focusPolicy() != Qt::NoFocus)
        widget->setFocus();
}

void CDialog::setEscapeButton(const Button& button)
{
    m_escape = button;
}

CDialog::Button CDialog::escapeButton() const
{
    if (pushButton(m_escape) != nullptr)
        return m_escape;
    if (pushButton(Cancel) != nullptr)
        return Cancel;
    if (m_shown.size() == 1)
        return m_shown.constFirst().button;
    for (const QDialogButtonBox::ButtonRole role : {QDialogButtonBox::RejectRole, QDialogButtonBox::NoRole}) {
        QList<Button> found;
        for (const Shown& each : m_shown) {
            if (roleOf(each.button) == role)
                found.append(each.button);
        }
        if (found.size() == 1)
            return found.constFirst();
    }
    return {};
}
