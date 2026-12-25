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


#include "chrono/sections_window/c_settings_file.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QStringList>

#include <algorithm>

// --- Version ------------------------------------------------------------
// c_settings_file.cpp 7.1.103

// --- Version history ----------------------------------------------------
// v7.1.103: One import and one export for every Chrono program
// v7.0.85: The window is called Preferences (D-079)
// v1.0.0: Moved into the Chrono C++ library
// v0.2.97: The file tells the program, its version and the time under Application and Backup; files of older versions still count
// v0.1.66: Initial release

namespace {

// The same for a number, for yes and no, and for their text.
QStringList comparable(const QVariant &value)
{
    return value.typeId() == QMetaType::QStringList || value.typeId() == QMetaType::QVariantList ? value.toStringList() : QStringList(value.toString());
}

} // namespace

CPassingSettings::CPassingSettings()
    : m_settings(m_folder.filePath(QStringLiteral("passing.ini")), QSettings::IniFormat)
{
}

QVariantMap CSettingsFile::values(const QJsonObject &part, int &skipped)
{
    QVariantMap values;
    for (auto each = part.begin(); each != part.end(); ++each) {
        const QJsonValue value = each.value();
        const auto isText = [](const QJsonValue &one) { return one.isString(); };
        const QJsonArray list = value.toArray();
        if (each.key().isEmpty() || value.isNull() || value.isObject() || (value.isArray() && !std::all_of(list.begin(), list.end(), isText)))
            ++skipped;
        else if (value.isArray())
            values.insert(each.key(), value.toVariant().toStringList());
        else
            values.insert(each.key(), value.toVariant());
    }
    return values;
}

QJsonObject CSettingsFile::part(const QSettings &settings)
{
    QJsonObject values;
    for (const QString &key : settings.allKeys())
        values.insert(key, QJsonValue::fromVariant(settings.value(key)));
    return values;
}

int CSettingsFile::countMissing(const QSettings &given, const QSettings &taken)
{
    const QStringList keys = given.allKeys();
    return static_cast<int>(std::count_if(keys.begin(), keys.end(), [&](const QString &key) {
        return !taken.contains(key) || comparable(given.value(key)) != comparable(taken.value(key));
    }));
}
