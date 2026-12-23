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

#include "chrono/sections_window/c_settings_file.h"
#include "chrono/sections_window/c_settings_section.h"

#include <QDate>

// --- Version ------------------------------------------------------------
// c_preferences_window.cpp 7.0.85

// --- Version history ----------------------------------------------------
// v7.0.85: The window is called Preferences (D-079)
// v6.0.82: Initial release: what only the window Settings has, from CSettingsWindow (D-075)

CPreferencesWindow::CPreferencesWindow(const QString &programName, QSettings *settings, QSize firstSize, QSize smallestSize, QWidget *parent)
    : CSettingsWindow(programName, settings, QStringLiteral("settings-window/place"), firstSize, smallestSize, Files::ImportAndExport, parent)
{
    setFileReader([this](const QString &path) { return readOwnFile(path); });
    showTexts();
}

QJsonObject CPreferencesWindow::fileParts() const
{
    CPassingSettings shown;
    for (const CSettingsPart *part : all()) {
        if (part->isExported())
            part->write(shown.settings());
    }
    return {{CSettingsFile::settingsPart, CSettingsFile::part(shown.settings())}};
}

CImportedSettings CPreferencesWindow::readOwnFile(const QString &path) const
{
    const CSettingsFile::Content file = CSettingsFile::read(path, programName());
    CImportedSettings imported;
    switch (file.problem) {
    case CSettingsFile::Problem::None:
        if (file.parts.value(CSettingsFile::settingsPart).isObject()) {
            imported.values = CSettingsFile::values(file.parts.value(CSettingsFile::settingsPart).toObject(), imported.skipped);
            break;
        }
        [[fallthrough]];
    case CSettingsFile::Problem::NoSettings:
        imported.refusal = tr("This file has no settings of %1, or it is damaged. Nothing was changed.\n\n%2").arg(programName(), path);
        break;
    case CSettingsFile::Problem::Unreadable:
        imported.refusal = tr("The file can't be read. Nothing was changed.\n\n%1").arg(path);
        break;
    case CSettingsFile::Problem::OtherProgram:
        imported.refusal = tr("This file has the settings of %1, not those of %2. Nothing was changed.\n\n%3").arg(file.program, programName(), path);
        break;
    }
    return imported;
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
    const QString filter = tr("Settings (*.json)");
    return {.importTitle = tr("Import Settings"),
            .exportTitle = tr("Export Settings"),
            .importTip = tr("Import all settings from a file"),
            .exportTip = tr("Export all settings to a file"),
            .fileName = tr("%1 settings %2", "the name of a file: program and date").arg(programName(), QDate::currentDate().toString(Qt::ISODate)),
            .importFilter = filter,
            .exportFilter = filter,
            .skipped = tr("Skipped settings: %1. This version of %2 doesn't know them, or their value isn't allowed.").arg(skipped).arg(programName())};
}

int CPreferencesWindow::smallestPageHeight() const
{
    return section(0)->sizeHint().height();
}
