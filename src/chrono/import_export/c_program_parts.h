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

#include "chrono/import_export/export_file.h"
#include "chrono/sections_window/c_settings_file.h"

#include <QJsonObject>
#include <QList>
#include <QString>
#include <QStringList>

#include <functional>
#include <optional>

// --- Version ------------------------------------------------------------
// c_program_parts.h 7.1.112

// --- Version history ----------------------------------------------------
// v7.1.112: The languages that the user defines are a part of the import and the export
// v7.1.110: The import dialog names the program that shortcuts are of (D-092)
// v7.1.109: Shortcut files that come with a program (D-091)
// v7.1.105: Activate theme after import, from the File menu
// v7.1.104: Preview in the import from the File menu
// v7.1.103: New: one import and one export for every Chrono program (D-085)

class QWidget;

namespace chrono {
struct VsCodeTheme;
}

// What a file from anywhere holds, recognized by its content and never by its name.
struct CFoundFile {
    enum class Kind { Nothing, Unreadable, ChronoFile, VsCodeTheme, OtherTheme, OtherShortcuts, OtherLanguages };
    Kind kind = Kind::Nothing;
    chrono::ExportFile content{};
    // The shortcuts of another program, for this one: what to load, made when it is used, because it depends on the shortcuts in use then. And
    // what has to be asked first; false when the user cancels.
    std::function<CImportedSettings()> shortcuts{};
    std::function<bool(QWidget *over)> ask{};
    // The name of the program that an OtherTheme is for, or that OtherShortcuts or OtherLanguages are of, as the user knows it.
    QString program{};
};

// What the user chose to import.
struct CChosenParts {
    QList<chrono::FilePart> parts;
    // The part of the window that asked: it waits there for Apply. Every other one counts at once.
    std::optional<chrono::FilePart> waiting{};
    QWidget *over = nullptr;
    // What happens with themes that count at once.
    enum class Themes {
        Chosen,     // as a window does it: the UI theme becomes Custom, and a program can choose an editor theme by the kind of the file
        Added,      // what is in use stays in use
        Activated,  // CProgramParts::activate() puts them in use, after everything else
    };
    Themes themes = Themes::Chosen;
    // A file before this one, of the same import, brought that part too: its window has been settled.
    bool isNext = false;
    bool countsAtOnce(chrono::FilePart part) const { return parts.contains(part) && waiting != part; }
};

// What a program tells of itself to the one import and the one export of every Chrono program (CImportExport): which parts it has. The settings, the
// keyboard shortcuts and the UI theme are ready in CWindowParts; a program derives from that to add its editor themes, the languages that the user defines and the files it knows besides.
class CProgramParts
{
public:
    virtual ~CProgramParts() = default;

    virtual QString programName() const = 0;
    virtual bool has(chrono::FilePart part) const = 0;

    // Puts everything in the file that there is of this part. Without anything the part isn't offered. Returns what the user has to know afterwards.
    virtual QStringList exportTo(chrono::ExportFile &file, chrono::FilePart part) = 0;

    // Puts what an older version of this program wrote where it is now.
    virtual void update(chrono::ExportFile &) const {}
    // Takes away the parts that can't be imported because they are damaged.
    virtual void leaveOutDamaged(chrono::ExportFile &) const {}
    // A file that no Chrono program wrote and that this program knows.
    virtual std::optional<CFoundFile> findOther(const QString &, const QByteArray &) const { return std::nullopt; }
    // The editor theme in a theme of VS Code, as a file of a Chrono program has it; empty when there is none.
    virtual QJsonObject editorThemeOf(const chrono::VsCodeTheme &) const { return {}; }

    // Whether preview() can show this part.
    virtual bool canPreview(chrono::FilePart) const { return false; }
    // Shows these parts in all windows, without keeping anything; a part that was shown and is not among them is as it was again. None ends the preview.
    virtual void preview(const CFoundFile &, const QList<chrono::FilePart> &) {}

    // Asks what has to be asked before anything changes, such as about unsaved changes that an import would replace, and can change what comes in. False
    // when the user wants to go on as it was.
    virtual bool prepare(CFoundFile &, const CChosenParts &) { return true; }
    // Takes one part over. Returns what the user has to know; adds to `failed` what could not be done, and then that is as it was.
    virtual QStringList take(chrono::FilePart part, const CFoundFile &file, const CChosenParts &chosen, QStringList &failed) = 0;
    // Puts the themes in use that take() just took over with Themes::Activated, whatever settings of the same file say: those that preview() shows.
    // Adds to `failed` as take() does.
    virtual void activate(QStringList &) {}
};
