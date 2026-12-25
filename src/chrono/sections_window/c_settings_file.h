// SPDX-License-Identifier: AGPL-3.0-only
//
// CSettingsFile, the file of Export and Import of the Preferences window of every Chrono program.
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

#include <QDateTime>
#include <QJsonObject>
#include <QSettings>
#include <QString>
#include <QTemporaryDir>
#include <QVariantMap>

// --- Version ------------------------------------------------------------
// c_settings_file.h 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.0.85: The window is called Preferences (D-079)
// v1.0.0: Moved into the Chrono C++ library
// v0.2.104: An import can be cancelled while the file is read
// v0.2.97: The file tells the program, its version and the time under Application and Backup; files of older versions still count
// v0.1.66: Initial release

// Settings that exist for a moment only, never those of the program: what Export writes, and what Import read.
class CPassingSettings
{
public:
    CPassingSettings();
    QSettings &settings() { return m_settings; }

private:
    QTemporaryDir m_folder;
    QSettings m_settings;
};

// What Import takes out of a file for one window.
struct CImportedSettings {
    QVariantMap values;   // as CSettingsPart::load() knows them
    int skipped = 0;      // what the file has and nothing can use
    QStringList notes;    // what the user has to know, each a paragraph
};

// The settings of a program as a part of a file of Export and Import (import_export/export_file.h).
namespace CSettingsFile {

// Its values: texts, lists of texts, numbers, and yes or no. Adds to `skipped` the values of another kind.
QVariantMap values(const QJsonObject &part, int &skipped);
// The other way around.
QJsonObject part(const QSettings &settings);
// How many of the settings `given` are not, or not with that value, in `taken`.
int countMissing(const QSettings &given, const QSettings &taken);

} // namespace CSettingsFile
