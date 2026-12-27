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

#include "chrono/import_export/c_existing_file_dialog.h"

#include "chrono/dialog/c_wrapped_label.h"
#include "chrono/import_export/c_import_export.h"

#include <QFileInfo>
#include <QVBoxLayout>

// --- Version ------------------------------------------------------------
// c_existing_file_dialog.cpp 7.1.112

// --- Version history ----------------------------------------------------
// v7.1.112: The languages that the user defines are a part of the import and the export
// v7.1.103: New: one import and one export for every Chrono program (D-085)

namespace {

constexpr int firstWidth = 460;
const QString indent = QStringLiteral("    ");

} // namespace

QStringList CExistingFileDialog::partsOf(const chrono::ExportFile &file)
{
    QStringList parts;
    for (const QString &program : file.programs()) {
        if (!file.settings(program).isEmpty())
            parts.append(tr("Settings of %1").arg(program));
        if (!file.shortcuts(program).isEmpty())
            parts.append(tr("Keyboard shortcuts of %1").arg(program));
        if (const QStringList languages = file.userLanguages(program).keys(); !languages.isEmpty())
            parts.append(QStringLiteral("%1: %2").arg(CImportExport::nameOf(chrono::FilePart::UserLanguages), languages.join(QStringLiteral(", "))));
    }
    if (!file.uiTheme().isEmpty())
        parts.append(CImportExport::nameOf(chrono::FilePart::UiTheme));
    if (const QStringList themes = file.editorThemes().keys(); !themes.isEmpty())
        parts.append(QStringLiteral("%1: %2").arg(CImportExport::nameOf(chrono::FilePart::EditorThemes, themes.size() == 1), themes.join(QStringLiteral(", "))));
    return parts;
}

CExistingFileDialog::CExistingFileDialog(const QString &path, const std::optional<chrono::ExportFile> &present, const chrono::ExportFile &exported,
                                         QWidget *parent)
    : CDialogWindow(parent)
{
    setWindowTitle(tr("Export"));
    setBlocking(true);
    const auto withParts = [](const QString &sentence, const chrono::ExportFile &file) {
        return sentence + QLatin1Char('\n') + indent + partsOf(file).join(QLatin1Char('\n') + indent);
    };
    QStringList paragraphs{tr("There is already a file \"%1\".").arg(QFileInfo(path).fileName())};
    if (present)
        paragraphs.append(withParts(tr("The file has:"), *present));
    else
        paragraphs.append(tr("It isn't a file of a Chrono program, or it can't be read, so nothing can be added to it."));
    paragraphs.append(withParts(tr("You export:"), exported));
    if (present)
        paragraphs.append(tr("Merge adds what you export to the file, in the place of the same parts. Everything else in the file stays."));
    auto *text = new CWrappedLabel(paragraphs.join(QStringLiteral("\n\n")));
    text->setTextFormat(Qt::PlainText);
    auto *column = new QVBoxLayout;
    column->addWidget(text);

    const Button overwrite(tr("Overwrite"));
    const Button merge(tr("Merge"));
    const Button rename(tr("Rename"));
    if (present)
        setContents(column, {overwrite, merge, rename, Cancel});
    else
        setContents(column, {overwrite, rename, Cancel});
    setDefaultButton(present ? merge : rename);
    setFirstSize(QSize(firstWidth, 0));
}

CExistingFileDialog::Answer CExistingFileDialog::ask()
{
    if (exec() != QDialog::Accepted)
        return Answer::Cancel;
    const Button clicked = clickedButton();
    return clicked == Button(tr("Overwrite")) ? Answer::Overwrite : clicked == Button(tr("Merge")) ? Answer::Merge : clicked == Button(tr("Rename")) ? Answer::Rename : Answer::Cancel;
}
