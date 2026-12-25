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

#pragma once

#include "chrono/dialog/c_dialog_window.h"
#include "chrono/import_export/export_file.h"

#include <QString>
#include <QStringList>

#include <optional>

// --- Version ------------------------------------------------------------
// c_existing_file_dialog.h 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: New: one import and one export for every Chrono program (D-085)

// Export to a file that is there already: says what the file has and what is exported, and asks what to do. Enter never overwrites.
class CExistingFileDialog : public CDialogWindow
{
    Q_OBJECT

public:
    enum class Answer { Overwrite, Merge, Rename, Cancel };

    // `present` is what the file has; without it, it is no file of a Chrono program that can be read, and nothing can be added to it.
    CExistingFileDialog(const QString &path, const std::optional<chrono::ExportFile> &present, const chrono::ExportFile &exported, QWidget *parent);

    Answer ask();

    // The parts of a file, one in each line.
    static QStringList partsOf(const chrono::ExportFile &file);
};
