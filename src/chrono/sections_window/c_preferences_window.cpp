// SPDX-License-Identifier: AGPL-3.0-only
//
// CPreferencesWindow, the window Preferences of every Chrono program.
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

#include "chrono/sections_window/c_preferences_window.h"

#include "chrono/import_export/c_import_export.h"
#include "chrono/import_export/c_window_parts.h"
#include "chrono/sections_window/c_settings_file.h"
#include "chrono/sections_window/c_settings_section.h"
#include "chrono/sections_window/pages/c_general_section.h"
// --- Version ------------------------------------------------------------
// c_preferences_window.cpp 7.1.108

// --- Version history ----------------------------------------------------
// v7.1.108: The smallest size of Preferences and Keyboard Shortcuts is the one the program asks for
// v7.1.103: One import and one export for every Chrono program
// v7.0.85: The window is called Preferences (D-079)
// v6.0.82: Initial release: what only the window Settings has, from CSettingsWindow (D-075)

CPreferencesWindow::CPreferencesWindow(const QString &programName, QSettings *settings, QSize firstSize, QSize smallestSize, QWidget *parent)
    : CSettingsWindow(programName, settings, QStringLiteral("settings-window/place"), firstSize, smallestSize, Files::ImportAndExport, parent)
{
    showTexts();
}

QJsonObject CPreferencesWindow::exported() const
{
    CPassingSettings shown;
    for (const CSettingsPart *part : all()) {
        if (part->isExported())
            part->write(shown.settings());
    }
    return CSettingsFile::part(shown.settings());
}

std::unique_ptr<CImportExport> CPreferencesWindow::ownImportExport()
{
    CGeneralProgram *program = nullptr;
    for (int index = 0; index < sectionCount(); ++index) {
        if (const auto *general = qobject_cast<CGeneralSection *>(section(index)))
            program = &general->program();
    }
    auto parts = std::make_unique<CWindowParts>(programName(), settings(), program, CWindowParts::Window{.open = [this] { return this; }}, CWindowParts::Window());
    return std::make_unique<CImportExport>(std::move(parts), settings());
}

QString CPreferencesWindow::titleText() const
{
    return tr("%1 - Preferences").arg(programName());
}

QString CPreferencesWindow::closeQuestion() const
{
    return tr("Save the changes you made in Preferences?");
}

CSettingsWindow::FileTexts CPreferencesWindow::fileTexts(int skipped) const
{
    return {.importTip = tr("Import all settings from a file"),
            .exportTip = tr("Export all settings to a file"),
            .skipped = tr("Skipped settings: %1. This version of %2 doesn't know them, or their value isn't allowed.").arg(skipped).arg(programName())};
}
