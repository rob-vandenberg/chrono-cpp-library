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

#include "sample_dialog.h"

#include "chrono/dialog/c_dialog_box.h"

#include <QWidget>

// --- Version ------------------------------------------------------------
// sample_message.cpp 5.1.75

// --- Version history ----------------------------------------------------
// v5.1.75: The sample message boxes are a CDialogBox (D-070)
// v3.1.49: What every sample dialog does moved to sample_dialog.h (D-038)
// v3.1.38: New: the sample message boxes do not block, and only their close button closes them (D-027)

namespace {

// A message box that a click explores (sample_dialog.h).
class SampleMessageBox : public SampleDialog<CDialogBox>
{
public:
    SampleMessageBox(Type type, const QString& text, const Buttons& buttons, QWidget* window)
        : SampleDialog<CDialogBox>(window, QStringLiteral("Sample message"), text, type, buttons)
    {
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
    using Type = CDialogBox::Type;
    SampleMessageBox* box = nullptr;
    switch (kind) {
    case SampleMessage::Information:
        box = new SampleMessageBox(Type::Information, QStringLiteral("The scan found 62 devices."), {CDialogBox::Ok}, window);
        break;
    case SampleMessage::Question:
        box = new SampleMessageBox(Type::Confirmation, QStringLiteral("Remove the device from the list?"),
                                   {CDialogBox::Yes, CDialogBox::No}, window);
        box->setDefaultButton(CDialogBox::Yes);
        break;
    case SampleMessage::Discard:
        box = new SampleMessageBox(Type::Confirmation, QStringLiteral("Save the changes to the list?"),
                                   {{CDialogBox::Discard}, {CDialogBox::Ok, CDialogBox::Cancel}}, window);
        break;
    case SampleMessage::Warning:
        box = new SampleMessageBox(Type::Warning, QStringLiteral("The list has changes that are not saved."), {CDialogBox::Ok}, window);
        break;
    case SampleMessage::Critical:
        box = new SampleMessageBox(Type::Critical, QStringLiteral("The list cannot be saved: the disk is full."), {CDialogBox::Ok}, window);
        break;
    }
    box->setObjectName(keyOf(kind));
    return box;
}

} // namespace

void showSampleMessage(QWidget* window, SampleMessage kind)
{
    auto* box = window->findChild<CDialogBox*>(keyOf(kind), Qt::FindDirectChildrenOnly);
    if (box == nullptr) {
        box = makeBox(window, kind);
        box->show();
    }
    box->raise();
    box->activateWindow();
}
