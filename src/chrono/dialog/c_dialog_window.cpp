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

#include "chrono/dialog/c_dialog_window.h"

#include "chrono/look/window_centring.h"
#include "chrono/look/program_scale.h"
#include "chrono/look/window_place.h"
#include "chrono/sections_window/c_window_look.h"

#include <QLabel>
#include <QPointer>
#include <QPushButton>
#include <QResizeEvent>
#include <QScopedValueRollback>
#include <QShowEvent>
#include <QSpacerItem>
#include <QVBoxLayout>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_dialog_window.cpp 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: A line for messages in the room above the buttons (D-080)
// v7.0.83: Files with clear names and places (D-076)
// v5.1.79: Two kinds: a window beside the main window, and a window with fields that blocks it; contents and buttons;
//          no minimize button (D-073)
// v5.1.75: New: every window built on QDialog (D-070)

namespace {

// A dialog stays above its parent's window, which stays usable; a plain window doesn't on X11. Whatever stands on top has no
// minimize button.
constexpr Qt::WindowFlags usualFlags = Qt::Dialog | Qt::WindowTitleHint | Qt::WindowSystemMenuHint | Qt::WindowCloseButtonHint;

} // namespace

CDialogWindow::CDialogWindow(QWidget* parent)
    : CDialog(parent)
{
    setWindowFlags(usualFlags | Qt::WindowMaximizeButtonHint);
    setSizeGripEnabled(false);
}

void CDialogWindow::setBlocking(bool isBlocking)
{
    if (isBlocking != this->isBlocking() && !isVisible())
        setWindowFlags(isBlocking ? usualFlags | Qt::CustomizeWindowHint : usualFlags | Qt::WindowMaximizeButtonHint);
    CDialog::setBlocking(isBlocking);
}

void CDialogWindow::keepPlace(QSettings& settings, const QString& key, QSize first, QSize smallest)
{
    auto* place = new chrono::WindowPlace(this, settings, key, first, smallest);
    place->openOnMainApplicationWindow();
}

// --- Contents and buttons -------------------------------------------------

void CDialogWindow::setContents(QLayout* contents, const Buttons& buttons)
{
    contents->setContentsMargins(0, 0, 0, 0);
    m_contents = new QWidget(this);
    m_contents->setLayout(contents);
    // What grows with the window, such as a list, gets the room; without it the contents stay at the top.
    const bool grows = contents->expandingDirections().testFlag(Qt::Vertical);
    m_column = new QVBoxLayout(this);
    m_column->setSpacing(0);
    m_column->setSizeConstraint(QLayout::SetNoConstraint);  // the window sets its own smallest size (refit)
    m_column->addWidget(m_contents, grows ? 1 : 0);
    m_gap = new QSpacerItem(0, aboveButtons, QSizePolicy::Minimum, grows ? QSizePolicy::Fixed : QSizePolicy::MinimumExpanding);
    m_column->addSpacerItem(m_gap);
    m_column->addWidget(makeButtonRow(buttons));
    if (const QList<Button> all = this->buttons(); !all.isEmpty()) {
        setEscapeButton(all.contains(Button(Cancel)) ? Button(Cancel) : all.constLast());
        const Button first = buttons.right.isEmpty() ? all.constFirst() : buttons.right.constFirst();
        setDefaultButton(first);
        pushButton(first)->clearFocus();  // the keyboard starts in the contents
    }
    CWindowLook::whenScaled(this, [this] { scaleContents(); });
}

void CDialogWindow::setMessageLine(QLabel* line)
{
    m_message = line;
    m_message->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    const int buttons = m_column->count() - 1;
    m_column->insertWidget(buttons, m_message);
    m_underMessage = new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Fixed);
    m_column->insertSpacerItem(buttons + 1, m_underMessage);
    scaleContents();
}

void CDialogWindow::press(const Button& button)
{
    const QPointer<CDialogWindow> guard(this);
    CDialog::press(button);
    if (guard == nullptr)
        return;
    if (button == escapeButton())
        reject();
    else
        accept();
}

QWidget* CDialogWindow::firstField() const
{
    for (QWidget* each = m_contents->nextInFocusChain(); m_contents->isAncestorOf(each); each = each->nextInFocusChain()) {
        if ((each->focusPolicy() & Qt::TabFocus) == Qt::TabFocus && each->isEnabled() && each->isVisibleTo(this))
            return each;
    }
    return nullptr;
}

// --- Size and place -------------------------------------------------------

void CDialogWindow::setFirstSize(QSize contents)
{
    m_firstContents = contents;
}

void CDialogWindow::scaleContents()
{
    const int margin = scaled(edge);
    m_column->setContentsMargins(margin, margin, margin, margin);
    int above = scaled(aboveButtons);
    if (m_message != nullptr) {
        // One line stands in the middle of the room.
        const int under = std::max(0, (above - m_message->fontMetrics().height()) / 2);
        m_message->setMinimumHeight(above - 2 * under);
        m_underMessage->changeSize(0, under, QSizePolicy::Minimum, QSizePolicy::Fixed);
        above = under;
    }
    m_gap->changeSize(0, above, QSizePolicy::Minimum, m_gap->sizePolicy().verticalPolicy());
    m_column->invalidate();
    // The window scales with its contents, up and down.
    const double scale = chrono::programScale() / 100.0;
    if (testAttribute(Qt::WA_Resized) && scale != m_scale && !isMaximized()) {
        const QSize wanted = (QSizeF(size()) * (scale / m_scale)).toSize();
        setMinimumSize(0, 0);
        QMetaObject::invokeMethod(this, [this, wanted] { resize(wanted); refit(); }, Qt::QueuedConnection);
    }
    m_scale = scale;
}

int CDialogWindow::heightNeeded(int width) const
{
    return m_column->hasHeightForWidth() ? m_column->totalHeightForWidth(width) : m_column->totalMinimumSize().height();
}

int CDialogWindow::roomAboveButtons() const
{
    return m_message == nullptr ? scaled(aboveButtons) : m_gap->sizeHint().height() + m_message->minimumHeight() + m_underMessage->sizeHint().height();
}

QSize CDialogWindow::openingSize() const
{
    const int margins = 2 * scaled(edge);
    const int width = std::max(scaled(m_firstContents.width()) + margins, m_column->totalMinimumSize().width());
    const int below = margins + roomAboveButtons() + buttonRow()->sizeHint().height();
    return {width, std::max(m_firstContents.height() > 0 ? scaled(m_firstContents.height()) + below : 0, heightNeeded(width))};
}

void CDialogWindow::refit()
{
    if (m_contents == nullptr || m_isFitting)
        return;
    const QScopedValueRollback isFitting(m_isFitting, true);
    m_column->activate();
    const int least = m_column->totalMinimumSize().width();
    const int across = std::max(width(), least);
    const int needed = heightNeeded(across);
    // As high as it had to be: it stays that, also when a text needs less room now. Made higher by the user, it stays higher.
    const bool wasLeast = height() <= m_leastHeight;
    m_leastHeight = needed;
    setMinimumSize(least, needed);
    if (wasLeast && height() != needed && !isMaximized())
        resize(across, needed);
}

void CDialogWindow::setVisible(bool isVisible)
{
    // One that keeps its size has it already (keepPlace), or from before it was closed.
    if (isVisible && !this->isVisible() && m_contents != nullptr && (isBlocking() || !testAttribute(Qt::WA_Resized))) {
        m_column->activate();
        setMinimumSize(0, 0);
        resize(openingSize());
    }
    CDialog::setVisible(isVisible);
}

void CDialogWindow::showEvent(QShowEvent* event)
{
    QPointer<QWidget> focused = focusWidget();
    if (!event->spontaneous()) {
        setClickedButton({});
        if (m_contents != nullptr) {
            m_leastHeight = 0;
            refit();
        }
        // A place that was kept, or that the user or the program gave it, stands already. One that blocks opens in the
        // middle every time.
        if (isBlocking() || !testAttribute(Qt::WA_Moved))
            chrono::centreOnMainWindow(this, mainWindow());
    }
    CDialog::showEvent(event);
    if (m_contents == nullptr || event->spontaneous())
        return;
    // The keyboard goes where the program put it, or where it was when the window closed; without that to the first field.
    if (focused == nullptr)
        focused = firstField();
    if (focused != nullptr)
        focused->setFocus();
}

void CDialogWindow::resizeEvent(QResizeEvent* event)
{
    CDialog::resizeEvent(event);
    // Narrower: a text takes more lines, and the window becomes higher at once.
    if (isVisible())
        refit();
}

bool CDialogWindow::event(QEvent* event)
{
    const bool isDone = CDialog::event(event);
    if (event->type() == QEvent::LayoutRequest && isVisible())
        refit();
    return isDone;
}
