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

#include "chrono/import_export/import_sentences.h"

#include "chrono/import_export/c_import_export.h"

#include <QStringList>

#include <algorithm>

// --- Version ------------------------------------------------------------
// import_sentences.cpp 7.1.112

// --- Version history ----------------------------------------------------
// v7.1.112: The languages that the user defines are a part of the import and the export
// v7.1.110: The import dialog names the program that shortcuts are of (D-092)
// v7.1.109: Shortcut files that come with a program (D-091)
// v7.1.103: New: one import and one export for every Chrono program (D-085)

namespace {

// "A", "A and B", "A, B and C".
QString joined(QStringList names)
{
    if (names.size() < 2)
        return names.join(QString());
    const QString last = names.takeLast();
    return CImportExport::tr("%1 and %2", "names of programs").arg(names.join(QStringLiteral(", ")), last);
}

// Of everything but the languages of the user.
QString unusableOthers(const CFoundFile &file, const QString &program, bool hasEditorThemes)
{
    const chrono::ExportFile &content = file.content;
    QStringList others = content.programs();
    others.removeIf([&content](const QString &each) { return content.settings(each).isEmpty() && content.shortcuts(each).isEmpty(); });
    const bool hasOwn = others.removeAll(program) > 0;
    const qsizetype themes = hasEditorThemes ? 0 : content.editorThemes().size();
    const bool hasSettings = std::any_of(others.begin(), others.end(), [&content](const QString &each) { return !content.settings(each).isEmpty(); });
    const bool hasShortcuts = std::any_of(others.begin(), others.end(), [&content](const QString &each) { return !content.shortcuts(each).isEmpty(); });

    // "Its settings" would be about the settings of this program too.
    if (hasOwn && !others.isEmpty()) {
        const QString ofOthers = CImportExport::tr("The settings and keyboard shortcuts of %1 in it can't be used in %2.").arg(joined(others), program);
        return themes == 0 ? ofOthers : ofOthers + QLatin1Char(' ') + CImportExport::tr("Its editor themes can't be used in %1.").arg(program);
    }
    if (hasSettings && hasShortcuts && themes > 0)
        return CImportExport::tr("Its settings, keyboard shortcuts and editor themes can't be used in %1.").arg(program);
    if (hasSettings && hasShortcuts)
        return CImportExport::tr("Its settings and keyboard shortcuts can't be used in %1.").arg(program);
    if (hasSettings && themes > 0)
        return CImportExport::tr("Its settings and editor themes can't be used in %1.").arg(program);
    if (hasShortcuts && themes > 0)
        return CImportExport::tr("Its keyboard shortcuts and editor themes can't be used in %1.").arg(program);
    if (hasSettings)
        return CImportExport::tr("Its settings can't be used in %1.").arg(program);
    if (hasShortcuts)
        return CImportExport::tr("Its keyboard shortcuts can't be used in %1.").arg(program);
    if (themes == 1)
        return CImportExport::tr("Its editor theme can't be used in %1.").arg(program);
    return themes > 0 ? CImportExport::tr("Its editor themes can't be used in %1.").arg(program) : QString();
}

} // namespace

QString import_sentences::whatItIs(const CFoundFile &file)
{
    switch (file.kind) {
    case CFoundFile::Kind::VsCodeTheme:
        return CImportExport::tr("This is a theme for VS Code.");
    case CFoundFile::Kind::OtherTheme:
        return CImportExport::tr("This is a theme for %1.").arg(file.program);
    case CFoundFile::Kind::OtherShortcuts:
        return CImportExport::tr("This file has the keyboard shortcuts of %1.").arg(file.program);
    case CFoundFile::Kind::OtherLanguages:
        return CImportExport::tr("This file has user defined languages of %1.").arg(file.program);
    case CFoundFile::Kind::ChronoFile:
    case CFoundFile::Kind::Nothing:
    case CFoundFile::Kind::Unreadable:
        break;
    }
    const QStringList makers = file.content.makers();
    return makers.isEmpty() ? CImportExport::tr("This file was made by a Chrono program.") : CImportExport::tr("This file was made by %1.").arg(joined(makers));
}

QString import_sentences::unusable(const CFoundFile &file, const QString &program, bool hasEditorThemes, bool hasUserLanguages)
{
    const QString others = unusableOthers(file, program, hasEditorThemes);
    const QStringList programs = file.content.programs();
    const bool hasUnusable = std::any_of(programs.begin(), programs.end(), [&](const QString &each) {
        return !file.content.userLanguages(each).isEmpty() && (each != program || !hasUserLanguages);
    });
    if (!hasUnusable)
        return others;
    return (others + QLatin1Char(' ') + CImportExport::tr("Its User Defined Languages can't be used in %1.").arg(program)).trimmed();
}
