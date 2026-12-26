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

#include "chrono/dialog/c_save_file_dialog.h"
#include "chrono/import_export/c_program_parts.h"

#include <QCoreApplication>
#include <QString>
#include <QStringList>

#include <functional>
#include <memory>
#include <optional>
#include <utility>

// --- Version ------------------------------------------------------------
// c_import_export.h 7.1.109

// --- Version history ----------------------------------------------------
// v7.1.109: Shortcut files that come with a program (D-091)
// v7.1.103: New: one import and one export for every Chrono program (D-085)

class QSettings;
class QWidget;

// The windows that ask for the files of Export and Import; they keep their place and size (D-047). The tests put their own in their place.
struct CSettingsFileDialogs {
    // Empty when cancelled.
    std::function<QStringList(QWidget *parent, const QString &folder)> chooseImport;
    // `question` is asked about a file that is there already.
    std::function<QString(QWidget *parent, const QString &proposed, const CSaveFileDialog::Question &question)> chooseExport;
};

// The one import and the one export of a program, from its File menu and from its windows (docs/import-and-export.md): the user picks a file, the program
// looks what is in it, and the user ticks what comes in; or the user ticks what goes out, into one file.
class CImportExport
{
    Q_DECLARE_TR_FUNCTIONS(CImportExport)

public:
    // `settings` keeps the last used folder and the places of the file windows.
    CImportExport(std::unique_ptr<CProgramParts> parts, QSettings *settings);
    ~CImportExport();

    // `own` is the part of the window that asks, over which the windows open: only that one is ticked at first, and it waits there for Apply. Without it,
    // from a menu, everything is ticked and counts at once.
    void importFiles(QWidget *over, std::optional<chrono::FilePart> own = std::nullopt);
    void exportFile(QWidget *over, std::optional<chrono::FilePart> own = std::nullopt);

    // The folder with shortcut files that come with the program. The import from the window Keyboard Shortcuts opens it as long as no other folder was used
    // there; it remembers that folder apart from the others. An export never proposes this folder.
    void setShortcutFilesFolder(const QString &folder) { m_shortcutFiles = folder; }

    void setFileDialogs(CSettingsFileDialogs dialogs) { m_dialogs = std::move(dialogs); }

    // As a tick box says it; `isOne` counts for editor themes.
    static QString nameOf(chrono::FilePart part, bool isOne = false);
    // The folder in which the file windows start: the last one used, else that of the documents.
    static QString lastFolder(const QSettings *settings);
    static void keepFolder(QSettings *settings, const QString &folder);

private:
    // Where an import from the window of this part starts, and what it remembers.
    QString importFolder(std::optional<chrono::FilePart> own) const;
    void keepImportFolder(std::optional<chrono::FilePart> own, const QString &folder);
    // Where an export starts.
    QString exportFolder() const;
    CFoundFile find(const QString &path) const;
    // False when the user doesn't want to go on, also not with the next file. `hasOwn`: whether a file before this one brought the own part, and then
    // whether this one did.
    bool importFile(const QString &path, QWidget *over, std::optional<chrono::FilePart> own, bool &hasOwn);
    bool import(CFoundFile file, const CChosenParts &chosen);
    // The parts as they are now, in one file.
    chrono::ExportFile exported(const QList<chrono::FilePart> &parts, QStringList &notes);
    // `notes`: what the user has to know about parts that were not offered.
    bool save(const QList<chrono::FilePart> &parts, QWidget *over, QStringList notes = {});

    std::unique_ptr<CProgramParts> m_parts;
    QSettings *m_settings;
    CSettingsFileDialogs m_dialogs;
    QString m_shortcutFiles;
};
