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

#include "sample_message.h"

#include "chrono/message_box/c_message_box.h"

#include <QCloseEvent>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QWidget>

// --- Version ------------------------------------------------------------
// sample_message.cpp 3.1.38

// --- Version history ----------------------------------------------------
// v3.1.38: New: the sample message boxes do not block, and only their close button closes them (D-027)

namespace {

// A message box that a click explores: its buttons do nothing, so a click on one only shows its colours.
class SampleMessageBox : public CMessageBox
{
public:
    SampleMessageBox(Icon icon, const QString& text, QWidget* window)
        : CMessageBox(icon, QStringLiteral("Sample message"), text, NoButton, window)
    {
        setModal(false);
        setWindowModality(Qt::NonModal);
        window->installEventFilter(this);
    }

    // A button, Esc and Enter end a message box through here: the sample box stays open.
    void done(int) override {}

protected:
    // The close button of the title bar: the only way it closes.
    void closeEvent(QCloseEvent* event) override
    {
        event->accept();
        deleteLater();
    }

    // It closes with the window it belongs to.
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (watched == parent() && (event->type() == QEvent::Close || event->type() == QEvent::Hide))
            close();
        return false;
    }
};

QString keyOf(SampleMessage kind)
{
    switch (kind) {
    case SampleMessage::Information: return QStringLiteral("sampleMessageInformation");
    case SampleMessage::Question: return QStringLiteral("sampleMessageQuestion");
    case SampleMessage::Discard: return QStringLiteral("sampleMessageDiscard");
    case SampleMessage::Warning: return QStringLiteral("sampleMessageWarning");
    case SampleMessage::Critical: return QStringLiteral("sampleMessageCritical");
    }
    return {};
}

// The box with the icon, text and buttons the program's own call gives it.
SampleMessageBox* makeBox(QWidget* window, SampleMessage kind)
{
    SampleMessageBox* box = nullptr;
    switch (kind) {
    case SampleMessage::Information:
        box = new SampleMessageBox(CMessageBox::Information, QStringLiteral("The scan found 62 devices."), window);
        box->setDefaultButton(box->addButton(CMessageBox::Ok));
        break;
    case SampleMessage::Question:
        box = new SampleMessageBox(CMessageBox::Question, QStringLiteral("Remove the device from the list?"), window);
        box->setDefaultButton(box->addButton(CMessageBox::Yes));
        box->addButton(CMessageBox::No);
        break;
    case SampleMessage::Discard: {
        box = new SampleMessageBox(CMessageBox::Question, QStringLiteral("Save the changes to the list?"), window);
        const QDialogButtonBox wordsOf(QDialogButtonBox::Discard);
        box->addButton(wordsOf.buttons().constFirst()->text(), CMessageBox::ResetRole);
        box->setDefaultButton(box->addButton(CMessageBox::Ok));
        box->addButton(CMessageBox::Cancel);
        break;
    }
    case SampleMessage::Warning:
        box = new SampleMessageBox(CMessageBox::Warning, QStringLiteral("The list has changes that are not saved."), window);
        box->setDefaultButton(box->addButton(CMessageBox::Ok));
        break;
    case SampleMessage::Critical:
        box = new SampleMessageBox(CMessageBox::Critical, QStringLiteral("The list cannot be saved: the disk is full."), window);
        box->setDefaultButton(box->addButton(CMessageBox::Ok));
        break;
    }
    box->setObjectName(keyOf(kind));
    return box;
}

} // namespace

void showSampleMessage(QWidget* window, SampleMessage kind)
{
    auto* box = window->findChild<CMessageBox*>(keyOf(kind), Qt::FindDirectChildrenOnly);
    if (box == nullptr) {
        box = makeBox(window, kind);
        box->show();
    }
    box->raise();
    box->activateWindow();
}
