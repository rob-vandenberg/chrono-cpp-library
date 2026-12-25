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

#include "chrono/dialog/c_save_file_dialog.h"

#include "chrono/dialog/c_dialog_box.h"
#include "chrono/dialog/file_name.h"

#include <QCoreApplication>
#include <QFileInfo>

// --- Version ------------------------------------------------------------
// c_save_file_dialog.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.0.96: A name that no file can have is refused in the window for saving
// v5.1.80: New: Qt's window for saving, with our own question about a file that exists (D-073)

namespace {

// Qt's own sentence, so that Qt's translation of it is used.
constexpr auto alreadyExists = "%1 already exists.\nDo you want to replace it?";

} // namespace

CSaveFileDialog::CSaveFileDialog(QWidget* parent, const QString& title)
    : QFileDialog(parent, title)
{
    setOption(QFileDialog::DontUseNativeDialog);
    setOption(QFileDialog::DontConfirmOverwrite);
    setAcceptMode(QFileDialog::AcceptSave);
    setFileMode(QFileDialog::AnyFile);
}

void CSaveFileDialog::done(int result)
{
    // Here the name is complete, with its extension, and a folder has been opened instead.
    const QString path = result == QDialog::Accepted ? selectedFiles().value(0) : QString();
    if (!chrono::canBeFileName(path.section(QLatin1Char('/'), -1))) {
        CDialogBox::ask(windowTitle(), tr("A file can't have this name."), CDialogBox::Type::Warning, CDialogBox::Ok, this);
        return;
    }
    const QFileInfo file(path);
    if (file.isFile() && m_question) {
        const Answer answer = m_question(path, this);
        if (answer == Answer::Stay)
            return;
        QFileDialog::done(answer == Answer::Leave ? static_cast<int>(QDialog::Rejected) : result);
        return;
    }
    if (file.isFile()) {
        const QString question = QCoreApplication::translate("QFileDialog", alreadyExists).arg(file.fileName());
        if (CDialogBox::ask(windowTitle(), question, CDialogBox::Type::Warning, {CDialogBox::Yes, CDialogBox::No}, this, CDialogBox::No) != CDialogBox::Button(CDialogBox::Yes))
            return;
    }
    QFileDialog::done(result);
}
