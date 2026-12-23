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

#include "chrono/dialog/c_dialog_box.h"

#include "chrono/look/colour_table.h"
#include "chrono/look/main_window.h"
#include "chrono/look/toolbar_icon.h"
#include "chrono/look/window_colours.h"

#include <QAccessible>
#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QFontMetrics>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QScreen>
#include <QSignalBlocker>
#include <QSpacerItem>
#include <QStyle>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_dialog_box.cpp 5.1.78

// --- Version history ----------------------------------------------------
// v5.1.78: A button's letter works without Alt only in a box without a part of its own
// v5.1.76: The room between the text and a part stays 6 beside an icon (D-071)
// v5.1.75: New: the dialog box of every Chrono program, with the behaviour of CMessageBox (D-070)

using chrono::BaseColour;

namespace {

// Pixels at 100%, as in CMessageBox.
constexpr int withoutIcon = 24;   // left of the text of a box without an icon, inside the edge
constexpr int iconSize = 48;
constexpr int beyondTitle = 50;   // a box is at least as wide as its title and this much
constexpr int usualTextWidth = 500;
constexpr double largestPartOfScreen = 0.9;

// The icon Qt gives a predefined button. Discard has none, as in the questions of CMessageBox::discard.
QStyle::StandardPixmap pictureOf(CDialogBox::StandardButton button)
{
    switch (button) {
    case CDialogBox::Ok: return QStyle::SP_DialogOkButton;
    case CDialogBox::Save: return QStyle::SP_DialogSaveButton;
    case CDialogBox::SaveAll: return QStyle::SP_DialogSaveAllButton;
    case CDialogBox::Open: return QStyle::SP_DialogOpenButton;
    case CDialogBox::Yes: return QStyle::SP_DialogYesButton;
    case CDialogBox::YesToAll: return QStyle::SP_DialogYesToAllButton;
    case CDialogBox::No: return QStyle::SP_DialogNoButton;
    case CDialogBox::NoToAll: return QStyle::SP_DialogNoToAllButton;
    case CDialogBox::Abort: return QStyle::SP_DialogAbortButton;
    case CDialogBox::Retry: return QStyle::SP_DialogRetryButton;
    case CDialogBox::Ignore: return QStyle::SP_DialogIgnoreButton;
    case CDialogBox::Close: return QStyle::SP_DialogCloseButton;
    case CDialogBox::Cancel: return QStyle::SP_DialogCancelButton;
    case CDialogBox::Help: return QStyle::SP_DialogHelpButton;
    case CDialogBox::Apply: return QStyle::SP_DialogApplyButton;
    case CDialogBox::Reset: return QStyle::SP_DialogResetButton;
    case CDialogBox::RestoreDefaults: return QStyle::SP_RestoreDefaultsButton;
    case CDialogBox::Discard:
    case CDialogBox::NoButton: break;
    }
    return QStyle::SP_CustomBase;
}

} // namespace

CDialogBox::CDialogBox(const QString& title, const QString& text, Type type, const Buttons& buttons, QWidget* parent)
    : CDialog(parent)
    , m_type(type)
    , m_icon(new QLabel(this))
    , m_text(new QLabel(text, this))
    , m_textWidth(usualTextWidth)
    , m_row(new QWidget(this))
    , m_inRow(new QHBoxLayout(m_row))
{
    // Shown as CMessageBox: modal, with only a close button.
    setModal(true);
    setWindowFlags(Qt::Dialog | Qt::MSWindowsFixedSizeDialogHint | Qt::WindowTitleHint | Qt::WindowSystemMenuHint
                   | Qt::WindowCloseButtonHint);
    setWindowTitle(title);
    // Qt's own names, as in CMessageBox, so that what finds the parts of a message box finds them here too.
    m_icon->setObjectName(QStringLiteral("qt_msgboxex_icon_label"));
    m_text->setObjectName(QStringLiteral("qt_msgbox_label"));
    m_icon->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_text->setTextInteractionFlags(Qt::TextInteractionFlags(
        style()->styleHint(QStyle::SH_MessageBox_TextInteractionFlags, nullptr, this)));
    m_text->setOpenExternalLinks(true);
    m_text->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    m_inRow->setContentsMargins(0, 0, 0, 0);
    for (const Button& each : buttons.left)
        addButton(each);
    m_inRow->addStretch(1);
    for (const Button& each : buttons.right)
        addButton(each);
}

// --- Asking ---------------------------------------------------------------

CDialogBox::Button CDialogBox::ask()
{
    const QPointer<CDialogBox> guard(this);
    exec();
    return guard != nullptr ? m_clicked : Button();
}

CDialogBox::Button CDialogBox::ask(const QString& title, const QString& text, Type type, const Buttons& buttons,
                                   QWidget* parent, const Button& defaultButton)
{
    CDialogBox box(title, text, type, buttons, parent);
    if (!defaultButton.isNone())
        box.setDefaultButton(defaultButton);
    return box.ask();
}

// --- Text and icon --------------------------------------------------------

QString CDialogBox::text() const
{
    return m_text->text();
}

void CDialogBox::setText(const QString& text)
{
    m_text->setText(text);
    refit();
}

void CDialogBox::setTextFormat(Qt::TextFormat format)
{
    m_text->setTextFormat(format);
    refit();
}

void CDialogBox::setTextVisible(bool isVisible)
{
    m_isTextVisible = isVisible;
    refit();
}

void CDialogBox::setTextWidth(int pixelsAtFullSize)
{
    m_textWidth = std::max(1, pixelsAtFullSize);
    refit();
}

QPixmap CDialogBox::icon() const
{
    const auto drawn = [this](const char* name, BaseColour colour) {
        const int side = scaled(iconSize);
        return chrono::toolbarIconIn(QLatin1String(name), chrono::coloursOf(this).base(colour))
            .pixmap(QSize(side, side), devicePixelRatioF());
    };
    switch (m_type) {
    case Type::Information: return drawn("message-information", BaseColour::Information);
    case Type::Confirmation: return drawn("message-question", BaseColour::Question);
    case Type::Success: return drawn("message-success", BaseColour::Success);
    case Type::Warning: return drawn("message-warning", BaseColour::Warning);
    case Type::Critical: return drawn("message-critical", BaseColour::Critical);
    case Type::Generic: break;
    }
    return {};
}

// --- Buttons --------------------------------------------------------------

void CDialogBox::addButton(const Button& button)
{
    auto* widget = new QPushButton(button.words(), m_row);
    if (button.standard() != NoButton)
        dress(widget, button.standard());
    connect(widget, &QPushButton::clicked, this, [this, button] { press(button); });
    m_inRow->addWidget(widget);
    m_shown.append({button, widget});
}

void CDialogBox::dress(QPushButton* widget, StandardButton standard)
{
    const QDialogButtonBox wordsOf{QDialogButtonBox::StandardButton(standard)};
    if (!wordsOf.buttons().isEmpty())
        widget->setText(wordsOf.buttons().constFirst()->text());
    const QStyle::StandardPixmap picture = pictureOf(standard);
    const bool hasIcon = picture != QStyle::SP_CustomBase
                         && widget->style()->styleHint(QStyle::SH_DialogButtonBox_ButtonsHaveIcons, nullptr, widget) != 0;
    widget->setIcon(hasIcon ? widget->style()->standardIcon(picture, nullptr, widget) : QIcon());
}

QDialogButtonBox::ButtonRole CDialogBox::roleOf(const Button& button)
{
    if (button.standard() == NoButton)
        return QDialogButtonBox::InvalidRole;
    const QDialogButtonBox one{QDialogButtonBox::StandardButton(button.standard())};
    return one.buttons().isEmpty() ? QDialogButtonBox::InvalidRole : one.buttonRole(one.buttons().constFirst());
}

QList<CDialogBox::Button> CDialogBox::buttons() const
{
    QList<Button> all;
    for (const Shown& each : m_shown)
        all.append(each.button);
    return all;
}

QPushButton* CDialogBox::pushButton(const Button& button) const
{
    const auto found = std::find_if(m_shown.cbegin(), m_shown.cend(), [&button](const Shown& each) { return each.button == button; });
    return found == m_shown.cend() ? nullptr : found->widget;
}

void CDialogBox::setDefaultButton(const Button& button)
{
    QPushButton* widget = pushButton(button);
    if (widget == nullptr)
        return;
    m_default = button;
    widget->setDefault(true);
    if (widget->focusPolicy() != Qt::NoFocus)
        widget->setFocus();
}

void CDialogBox::setEscapeButton(const Button& button)
{
    m_escape = button;
}

CDialogBox::Button CDialogBox::escapeButton() const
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

int CDialogBox::resultOf(const Button& button) const
{
    // As in CMessageBox: a predefined button gives its value, one of the program's own its place and 2, out of the way of
    // QDialog's Rejected and Accepted.
    if (button.standard() != NoButton)
        return button.standard();
    int place = 0;
    for (const Shown& each : m_shown) {
        if (each.button == button)
            return QDialog::Accepted + place + 1;
        if (each.button.standard() == NoButton)
            ++place;
    }
    return -1;
}

void CDialogBox::press(const Button& button)
{
    m_clicked = button;
    const QPointer<CDialogBox> guard(this);
    emit buttonClicked(button);
    if (guard != nullptr)
        done(resultOf(button));
}

// --- Showing and closing --------------------------------------------------

void CDialogBox::done(int result)
{
    // As CMessageBox: closed (and deleted when asked) as QDialog closes, then accepted or rejected by the role of the
    // button clicked, then finished with the button's result.
    const QPointer<CDialogBox> guard(this);
    {
        const QSignalBlocker quiet(this);
        QDialog::done(result);
    }
    if (guard == nullptr)
        return;
    int code = result;
    switch (roleOf(m_clicked)) {
    case QDialogButtonBox::AcceptRole:
    case QDialogButtonBox::YesRole: code = QDialog::Accepted; break;
    case QDialogButtonBox::RejectRole:
    case QDialogButtonBox::NoRole: code = QDialog::Rejected; break;
    default: break;
    }
    if (code == QDialog::Accepted)
        emit accepted();
    else if (code == QDialog::Rejected)
        emit rejected();
    if (guard != nullptr)
        emit finished(result);
}

void CDialogBox::showEvent(QShowEvent* event)
{
    m_clicked = {};
    // A field of the box's own part keeps the keyboard when the program gave it to one.
    QPointer<QWidget> focused = focusWidget();
    const bool isInPart = m_part != nullptr && focused != nullptr && (m_part == focused || m_part->isAncestorOf(focused));
    if (m_default.isNone()) {
        const auto accepts = [](const Shown& each) { return roleOf(each.button) == QDialogButtonBox::AcceptRole; };
        if (const auto first = std::find_if(m_shown.cbegin(), m_shown.cend(), accepts); first != m_shown.cend())
            setDefaultButton(first->button);
    }
    fit();
    if (!event->spontaneous())
        chrono::centreOnMainWindow(this, mainWindow());
    CDialog::showEvent(event);
    if (isInPart && focused != nullptr)
        focused->setFocus();
    else if (QPushButton* first = pushButton(m_default); first != nullptr && first->focusPolicy() != Qt::NoFocus)
        first->setFocus();
    // A box with a part of its own is a small window, not a message.
    if (m_part == nullptr) {
        QAccessibleEvent alert(this, QAccessible::Alert);
        QAccessible::updateAccessibility(&alert);
    }
}

void CDialogBox::closeEvent(QCloseEvent* event)
{
    // As CMessageBox: the close button stands for the escape button; without one, or while that is gray, the box stays.
    const Button escape = escapeButton();
    const QPushButton* widget = pushButton(escape);
    if (widget == nullptr || !widget->isEnabled()) {
        event->ignore();
        return;
    }
    const QPointer<CDialogBox> guard(this);
    m_clicked = escape;
    QDialog::closeEvent(event);
    if (guard != nullptr)
        setResult(resultOf(escape));
}

void CDialogBox::keyPressEvent(QKeyEvent* event)
{
    if (event->matches(QKeySequence::Cancel)) {
        if (QPushButton* escape = pushButton(escapeButton()))
            escape->click();
        return;
    }
    if (event == QKeySequence::Copy && !m_text->hasSelectedText()) {
        QApplication::clipboard()->setText(copiedText());
        return;
    }
    // As CMessageBox: a button's letter clicks it without Alt. Not in a box with a part of its own, such as fields: a letter typed there
    // is no answer.
    if (m_part == nullptr && (event->modifiers() & (Qt::AltModifier | Qt::ControlModifier | Qt::MetaModifier)) == 0) {
        const int key = event->key() & ~int(Qt::KeyboardModifierMask);
        for (const Shown& each : std::as_const(m_shown)) {
            const QKeySequence shortcut = each.widget->shortcut();
            if (key != 0 && !shortcut.isEmpty() && key == shortcut[0].key()) {
                each.widget->animateClick();
                return;
            }
        }
    }
    CDialog::keyPressEvent(event);
}

QString CDialogBox::copiedText() const
{
    const QString separator = QStringLiteral("---------------------------\n");
    QString copied = separator + windowTitle() + QLatin1Char('\n') + separator + m_text->text() + QLatin1Char('\n') + separator;
    for (const Shown& each : m_shown)
        copied += each.widget->text() + QStringLiteral("   ");
    return copied + QLatin1Char('\n') + separator;
}

void CDialogBox::changeEvent(QEvent* event)
{
    if (event->type() == QEvent::StyleChange) {
        m_text->setTextInteractionFlags(Qt::TextInteractionFlags(
            style()->styleHint(QStyle::SH_MessageBox_TextInteractionFlags, nullptr, this)));
    }
    if (event->type() == QEvent::StyleChange || event->type() == QEvent::LanguageChange) {
        for (const Shown& each : std::as_const(m_shown)) {
            if (each.button.standard() != NoButton)
                dress(each.widget, each.button.standard());
        }
    }
    // Another scaling comes with another font: every size again.
    if (event->type() == QEvent::StyleChange || event->type() == QEvent::LanguageChange || event->type() == QEvent::FontChange
        || event->type() == QEvent::ApplicationFontChange)
        refit();
    CDialog::changeEvent(event);
}

// --- Size -----------------------------------------------------------------

void CDialogBox::setPart(QWidget* part)
{
    if (m_part != nullptr && m_part != part)
        delete m_part;
    m_part = part;
    if (part != nullptr) {
        part->setParent(this);
        part->show();
        // Reached with Tab before the buttons.
        QWidget* last = previousInFocusChain();
        for (const Shown& each : std::as_const(m_shown)) {
            setTabOrder(last, each.widget);
            last = each.widget;
        }
    }
    refit();
}

void CDialogBox::refit()
{
    if (isVisible())
        fit();
}

void CDialogBox::layOut()
{
    // As CMessageBox: the icon over two rows and the text beside it, below the text the box's own part; then the buttons
    // over the full width.
    const QPixmap picture = icon();
    m_icon->setPixmap(picture);
    const bool hasIcon = !picture.isNull();
    m_icon->setVisible(hasIcon);
    m_text->setVisible(m_isTextVisible);
    delete m_grid;
    m_grid = new QGridLayout(this);
    const int margin = scaled(edge);
    m_grid->setContentsMargins(margin, margin, margin, margin);
    m_grid->setHorizontalSpacing(0);
    m_grid->setVerticalSpacing(scaled(betweenParts));
    m_grid->setSizeConstraint(QLayout::SetNoConstraint);  // the box sets its own size (fit)
    if (hasIcon)
        m_grid->addWidget(m_icon, 0, 0, 2, 1, Qt::AlignTop);
    // The room left of the text: beside the icon, or inside the edge without one. A part of its own starts at the edge.
    const int beside = hasIcon ? scaled(besideIcon) : m_part != nullptr ? 0 : scaled(withoutIcon);
    m_grid->addItem(new QSpacerItem(beside, 0, QSizePolicy::Fixed, QSizePolicy::Fixed), 0, hasIcon ? 1 : 0);
    const int textColumn = hasIcon ? 2 : 1;
    int row = 0;
    if (m_isTextVisible || m_part == nullptr)
        m_grid->addWidget(m_text, row++, textColumn);
    if (m_part != nullptr) {
        // What the icon is higher than the two together goes below the part, not between them.
        m_grid->setRowStretch(row, 1);
        m_grid->addWidget(m_part, row++, textColumn, Qt::AlignTop);
    }
    m_grid->addWidget(m_row, hasIcon ? std::max(row, 2) : row, 0, 1, m_grid->columnCount());
}

void CDialogBox::fit()
{
    layOut();
    // On the row itself, not on its layout: only that tells the box that the row's height changed.
    m_row->setContentsMargins(0, 0, 0, 0);

    // As CMessageBox: the text on one line while the box stays within the text width, else wrapped and the box that wide;
    // never wider than 90% of the screen, and at least as wide as the title.
    const QScreen* shownOn = screen();
    const int screenWidth = shownOn != nullptr ? shownOn->availableGeometry().width() : scaled(m_textWidth);
    const int largest = std::max(1, int(screenWidth * largestPartOfScreen));
    const int softLimit = std::min(scaled(m_textWidth), largest);
    m_text->setWordWrap(false);
    int width = layoutMinimumWidth();
    if (width > softLimit) {
        m_text->setWordWrap(true);
        width = std::min(std::max(softLimit, layoutMinimumWidth()), largest);
    }
    const QFontMetrics titleFont(QApplication::font("QMdiSubWindowTitleBar"));
    width = std::max(width, std::min(titleFont.horizontalAdvance(windowTitle()) + scaled(beyondTitle), largest));
    placeAt(width);

    // The spacing standard: 24 pixels between the lowest of the contents and the buttons, measured, whichever is lowest.
    int lowest = -1;
    for (const QWidget* part : {static_cast<QWidget*>(m_icon), static_cast<QWidget*>(m_text), m_part.data()}) {
        if (part != nullptr && part->isVisibleTo(this))
            lowest = std::max(lowest, part->geometry().bottom() - part->contentsMargins().bottom());
    }
    if (lowest >= 0) {
        const int gap = m_row->geometry().top() - lowest - 1;
        m_row->setContentsMargins(0, std::max(0, scaled(aboveButtons) - gap), 0, 0);
        placeAt(width);
    }
}

void CDialogBox::placeAt(int width)
{
    m_grid->invalidate();
    m_grid->activate();
    const int height = m_grid->hasHeightForWidth() ? m_grid->totalHeightForWidth(width) : m_grid->totalMinimumSize().height();
    setFixedSize(width, height);
    m_grid->setGeometry(rect());
}

int CDialogBox::layoutMinimumWidth()
{
    m_grid->invalidate();
    m_grid->activate();
    return m_grid->totalMinimumSize().width();
}
